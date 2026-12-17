#include "MotorUdpLink.h"

#include "protocol/MotorPacket.h"
#include <QDateTime>
#include <QHostAddress>

MotorUdpLink::MotorUdpLink(const ReceiverConfig &config, QObject *parent)
    : QObject(parent), config_(config)
{
    connect(&ackSocket_, &QUdpSocket::readyRead, this, &MotorUdpLink::readPendingDatagrams);
    connect(&timeoutTimer_, &QTimer::timeout, this, &MotorUdpLink::checkTimeout);
    timeoutTimer_.setSingleShot(true);
}

bool MotorUdpLink::start(QString &error)
{
    if (!ackSocket_.bind(QHostAddress(config_.bindAddress), config_.motorAckPort)) {
        error = QStringLiteral("Motor ACK UDP bind %1:%2 failed: %3")
                    .arg(config_.bindAddress).arg(config_.motorAckPort).arg(ackSocket_.errorString());
        return false;
    }
    if (!config_.motorCommandsEnabled) {
        setStatus(QStringLiteral("DISABLED · ACK listener ready on %1:%2")
                      .arg(config_.bindAddress).arg(config_.motorAckPort));
        return true;
    }
    QHostAddress sensor;
    if (!sensor.setAddress(config_.sensorAddress) || sensor.protocol() != QAbstractSocket::IPv4Protocol ||
        sensor.isNull() || sensor.isMulticast() || sensor == QHostAddress::Broadcast ||
        sensor == QHostAddress::AnyIPv4) {
        error = QStringLiteral("Motor commands enabled, but sensor_ip is missing or not a valid unicast IPv4 address");
        return false;
    }
    setStatus(QStringLiteral("READY · %1 · sensor %2:%3 · ACK %4:%5")
                  .arg(config_.motorSimulationMode
                           ? QStringLiteral("SIMULATION ONLY · physical output disabled")
                           : QStringLiteral("commands enabled"))
                  .arg(sensor.toString()).arg(config_.motorCommandPort)
                  .arg(config_.bindAddress).arg(config_.motorAckPort));
    return true;
}

bool MotorUdpLink::sendCommand(int direction, int rpm)
{
    if (!config_.motorCommandsEnabled) {
        setStatus(QStringLiteral("BLOCKED · motor commands are disabled in receiver config"));
        return false;
    }
    if (outstandingCommand_) {
        setStatus(QStringLiteral("BLOCKED · command %1 is awaiting ACK").arg(*outstandingCommand_));
        return false;
    }
    if (direction < 0 || direction > 2 || rpm < 0 || rpm > 65535 ||
        (direction == 0 ? rpm != 0 : (rpm != 50 && rpm != 60 && rpm != 70))) {
        setStatus(QStringLiteral("BLOCKED · invalid direction or RPM"));
        return false;
    }
    QHostAddress sensor(config_.sensorAddress);
    Protocol::MotorPacket packet{1, quint8(direction), nextCommandId_, quint16(rpm)};
    const auto encoded = Protocol::encodeMotorPacket(packet);
    if (commandSocket_.writeDatagram(reinterpret_cast<const char *>(encoded.data()), qsizetype(encoded.size()),
                                     sensor, config_.motorCommandPort) != qsizetype(encoded.size())) {
        setStatus(QStringLiteral("ERROR · UDP command send failed: %1").arg(commandSocket_.errorString()));
        return false;
    }
    outstandingCommand_ = nextCommandId_++;
    if (nextCommandId_ == 0)
        nextCommandId_ = 1;
    timeoutTimer_.start(config_.motorAckTimeoutMs);
    setStatus(QStringLiteral("WAITING · command %1 sent; awaiting ACK").arg(*outstandingCommand_));
    return true;
}

void MotorUdpLink::readPendingDatagrams()
{
    while (ackSocket_.hasPendingDatagrams()) {
        if (ackSocket_.pendingDatagramSize() != 12) {
            QByteArray drop(1, Qt::Uninitialized);
            ackSocket_.readDatagram(drop.data(), drop.size());
            emit errorOccurred(QStringLiteral("Rejected malformed motor ACK datagram length"));
            continue;
        }
        char bytes[12];
        QHostAddress sender;
        quint16 senderPort = 0;
        if (ackSocket_.readDatagram(bytes, sizeof(bytes), &sender, &senderPort) != sizeof(bytes))
            continue;
        QHostAddress expectedSensor;
        if (!config_.sensorAddress.isEmpty() && expectedSensor.setAddress(config_.sensorAddress) &&
            sender != expectedSensor) {
            emit errorOccurred(QStringLiteral("Ignored motor ACK from unexpected source %1").arg(sender.toString()));
            continue;
        }
        Protocol::MotorPacket ack;
        if (!Protocol::decodeMotorPacket(reinterpret_cast<const uint8_t *>(bytes), sizeof(bytes), ack) || ack.type != 2) {
            emit errorOccurred(QStringLiteral("Rejected invalid motor ACK or CRC"));
            continue;
        }
        if (!outstandingCommand_ || ack.commandId != *outstandingCommand_) {
            emit errorOccurred(QStringLiteral("Ignored unmatched or duplicate ACK for command %1").arg(ack.commandId));
            continue;
        }
        timeoutTimer_.stop();
        const QStringList labels = config_.motorSimulationMode
            ? QStringList{QStringLiteral("rejected by simulator"),
                          QStringLiteral("SIMULATED ACCEPTANCE · no physical movement"),
                          QStringLiteral("unexpected simulator status 2 · no physical movement"),
                          QStringLiteral("unexpected simulator status 3 · no physical confirmation")}
            : QStringList{QStringLiteral("rejected"), QStringLiteral("accepted"),
                          QStringLiteral("forwarded"), QStringLiteral("controller confirmed")};
        lastAck_ = QStringLiteral("Command %1 · %2 · %3")
                       .arg(ack.commandId).arg(labels.at(ack.direction))
                       .arg(QDateTime::currentDateTime().toString(Qt::ISODateWithMs));
        outstandingCommand_.reset();
        emit acknowledgementChanged(lastAck_);
        setStatus(QStringLiteral("ACK received · %1").arg(lastAck_));
    }
}

void MotorUdpLink::checkTimeout()
{
    if (!outstandingCommand_)
        return;
    setStatus(QStringLiteral("TIMEOUT · no ACK for command %1").arg(*outstandingCommand_));
    lastAck_ = QStringLiteral("Timed out waiting for command %1").arg(*outstandingCommand_);
    outstandingCommand_.reset();
    emit acknowledgementChanged(lastAck_);
}

void MotorUdpLink::setStatus(const QString &status)
{
    if (status_ == status)
        return;
    status_ = status;
    emit statusChanged(status_);
}
