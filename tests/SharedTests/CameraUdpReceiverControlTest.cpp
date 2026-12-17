#include "network/CameraUdpReceiver.h"
#include "protocol/JpegPacketizer.h"

#include <QBuffer>
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QImage>
#include <QThread>
#include <QUdpSocket>

#include <cstdlib>
#include <functional>
#include <iostream>

namespace {

void require(bool condition, const char *message)
{
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

bool waitFor(const std::function<bool()> &condition, int timeoutMs = 1000)
{
    QElapsedTimer timer;
    timer.start();
    while (!condition() && timer.elapsed() < timeoutMs) {
        QCoreApplication::processEvents();
        QThread::msleep(1);
    }
    QCoreApplication::processEvents();
    return condition();
}

QByteArray makeJpeg()
{
    QImage image(24, 16, QImage::Format_RGB32);
    image.fill(Qt::blue);
    QByteArray jpeg;
    QBuffer buffer(&jpeg);
    require(buffer.open(QIODevice::WriteOnly) && image.save(&buffer, "JPEG"), "create JPEG fixture");
    return jpeg;
}

void sendFrame(QUdpSocket &sender, quint16 port, quint32 frameId, const QByteArray &jpeg)
{
    Protocol::UdpPacketList packets;
    const std::vector<uint8_t> bytes(jpeg.begin(), jpeg.end());
    require(Protocol::packetizeJpegFrame(bytes, frameId, frameId, packets), "packetize JPEG fixture");
    for (const auto &packet : packets) {
        require(sender.writeDatagram(reinterpret_cast<const char *>(packet.data()), qsizetype(packet.size()),
                                     QHostAddress::LocalHost, port) == qsizetype(packet.size()),
                "send camera UDP packet");
    }
}

} // namespace

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    ReceiverConfig config;
    config.bindAddress = QStringLiteral("127.0.0.1");
    config.cameraPort = 0;
    CameraUdpReceiver receiver(config);
    int frames = 0;
    QObject::connect(&receiver, &CameraUdpReceiver::frameReceived, &app,
                     [&frames](const QImage &, quint32, quint16) { ++frames; });
    QUdpSocket sender;
    const QByteArray jpeg = makeJpeg();
    QString error;

    if (!receiver.start(error)) {
        std::cerr << "Camera receiver bind error: " << error.toStdString() << '\n';
        require(false, "Start binds the camera receiver");
    }
    require(receiver.localPort() != 0, "Start selects a UDP port");
    sendFrame(sender, receiver.localPort(), 1, jpeg);
    require(waitFor([&] { return frames == 1; }), "live camera frame is displayed after Start");

    receiver.setPaused(true);
    const quint16 listeningPort = receiver.localPort();
    require(listeningPort != 0, "Pause keeps the UDP socket open");
    sendFrame(sender, listeningPort, 2, jpeg);
    QThread::msleep(20);
    QCoreApplication::processEvents();
    require(frames == 1, "Pause discards incoming camera frames");

    receiver.setPaused(false);
    sendFrame(sender, listeningPort, 3, jpeg);
    require(waitFor([&] { return frames == 2; }), "Resume displays a newly received frame");

    receiver.stop();
    require(receiver.localPort() == 0, "Stop closes the UDP socket");
    require(receiver.start(error), "Start reopens the receiver after Stop");
    sendFrame(sender, receiver.localPort(), 4, jpeg);
    require(waitFor([&] { return frames == 3; }), "camera frames arrive after Stop and Start");

    std::cout << "PASS: camera Start/Pause/Resume/Stop/restart\n";
    return EXIT_SUCCESS;
}
