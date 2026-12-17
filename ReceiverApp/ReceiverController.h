#pragma once

#include "ReceiverConfig.h"
#include "network/CameraUdpReceiver.h"
#include "network/GpsUdpReceiver.h"
#include "network/MotorUdpLink.h"

#include <QImage>
#include <QObject>

class ReceiverController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString cameraStatus READ cameraStatus NOTIFY cameraStatusChanged)
    Q_PROPERTY(QString gpsStatus READ gpsStatus NOTIFY gpsStatusChanged)
    Q_PROPERTY(QString gpsDetails READ gpsDetails NOTIFY gpsDetailsChanged)
    Q_PROPERTY(QString motorStatus READ motorStatus NOTIFY motorStatusChanged)
    Q_PROPERTY(QString lastAck READ lastAck NOTIFY lastAckChanged)
    Q_PROPERTY(QString cameraSource READ cameraSource NOTIFY cameraImageChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(bool motorCommandsEnabled READ motorCommandsEnabled CONSTANT)
    Q_PROPERTY(bool cameraRunning READ cameraRunning NOTIFY cameraControlsChanged)
    Q_PROPERTY(bool cameraPaused READ cameraPaused NOTIFY cameraControlsChanged)
public:
    explicit ReceiverController(const ReceiverConfig &config, QObject *parent = nullptr);
    bool start(QString &error);
    QString cameraStatus() const { return cameraStatus_; }
    QString gpsStatus() const { return gpsStatus_; }
    QString gpsDetails() const { return gpsDetails_; }
    QString motorStatus() const { return motor_.status(); }
    QString lastAck() const { return motor_.lastAck(); }
    QString cameraSource() const { return QStringLiteral("image://camera/live?%1").arg(cameraRevision_); }
    QString lastError() const { return lastError_; }
    bool motorCommandsEnabled() const { return motor_.commandsEnabled(); }
    bool cameraRunning() const { return cameraRunning_; }
    bool cameraPaused() const { return cameraPaused_; }
    Q_INVOKABLE void startCamera();
    Q_INVOKABLE void stopCamera();
    Q_INVOKABLE void toggleCameraPause();
    QImage cameraImage() const { return cameraImage_; }
    Q_INVOKABLE bool requestMotorCommand(int direction, int rpm) { return motor_.sendCommand(direction, rpm); }

signals:
    void cameraStatusChanged();
    void gpsStatusChanged();
    void gpsDetailsChanged();
    void motorStatusChanged();
    void lastAckChanged();
    void cameraImageChanged();
    void cameraControlsChanged();
    void lastErrorChanged();
    void errorOccurred(const QString &error);

private:
    ReceiverConfig config_;
    CameraUdpReceiver camera_;
    GpsUdpReceiver gps_;
    MotorUdpLink motor_;
    QImage cameraImage_;
    QString cameraStatus_ = QStringLiteral("Not started");
    QString gpsStatus_ = QStringLiteral("Not started");
    QString gpsDetails_ = QStringLiteral("No GPS telemetry received");
    QString lastError_ = QStringLiteral("No errors");
    quint64 cameraRevision_ = 0;
    bool cameraRunning_ = false;
    bool cameraPaused_ = false;
};
