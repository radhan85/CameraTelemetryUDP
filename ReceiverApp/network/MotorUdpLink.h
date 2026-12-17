#pragma once

#include "../ReceiverConfig.h"
#include <QObject>
#include <QTimer>
#include <QUdpSocket>
#include <optional>

class MotorUdpLink : public QObject {
    Q_OBJECT
public:
    explicit MotorUdpLink(const ReceiverConfig &config, QObject *parent = nullptr);
    bool start(QString &error);
    QString status() const { return status_; }
    QString lastAck() const { return lastAck_; }
    bool commandsEnabled() const { return config_.motorCommandsEnabled; }
    Q_INVOKABLE bool sendCommand(int direction, int rpm);

signals:
    void statusChanged(const QString &status);
    void acknowledgementChanged(const QString &acknowledgement);
    void errorOccurred(const QString &error);

private slots:
    void readPendingDatagrams();
    void checkTimeout();

private:
    void setStatus(const QString &status);
    ReceiverConfig config_;
    QUdpSocket commandSocket_;
    QUdpSocket ackSocket_;
    QTimer timeoutTimer_;
    quint32 nextCommandId_ = 1;
    std::optional<quint32> outstandingCommand_;
    QString status_ = QStringLiteral("DISABLED · motor command transmission is off");
    QString lastAck_ = QStringLiteral("No acknowledgement received");
};
