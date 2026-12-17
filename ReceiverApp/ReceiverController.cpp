#include "ReceiverController.h"

#include <QDateTime>

ReceiverController::ReceiverController(const ReceiverConfig &config, QObject *parent)
    : QObject(parent), config_(config), camera_(config, this), gps_(config, this), motor_(config, this)
{
    connect(&camera_, &CameraUdpReceiver::frameReceived, this,
            [this](const QImage &image, quint32, quint16) {
        cameraImage_ = image;
        ++cameraRevision_;
        emit cameraImageChanged();
    });
    connect(&camera_, &CameraUdpReceiver::statusChanged, this, [this](const QString &status) {
        if (cameraStatus_ != status) { cameraStatus_ = status; emit cameraStatusChanged(); }
    });
    connect(&gps_, &GpsUdpReceiver::statusChanged, this, [this](const QString &status) {
        if (gpsStatus_ != status) { gpsStatus_ = status; emit gpsStatusChanged(); }
    });
    connect(&gps_, &GpsUdpReceiver::telemetryReceived, this, [this](const GpsTelemetry &g) {
        gpsDetails_ = QStringLiteral("%1\nLatitude  %2°\nLongitude %3°\nAltitude  %4 m\nFix       %5\nSatellites %6\nSequence  %7 · source %8")
            .arg(QDateTime::fromMSecsSinceEpoch(g.timestampMs).toString(Qt::ISODateWithMs))
            .arg(g.latitude, 0, 'f', 6).arg(g.longitude, 0, 'f', 6).arg(g.altitudeM, 0, 'f', 1)
            .arg(g.fixQuality).arg(g.satelliteCount).arg(g.sequence).arg(g.source);
        emit gpsDetailsChanged();
    });
    auto recordError = [this](const QString &error) {
        lastError_ = error;
        emit lastErrorChanged();
        emit errorOccurred(error);
    };
    connect(&camera_, &CameraUdpReceiver::errorOccurred, this, recordError);
    connect(&gps_, &GpsUdpReceiver::invalidDatagram, this, recordError);
    connect(&motor_, &MotorUdpLink::errorOccurred, this, recordError);
    connect(&motor_, &MotorUdpLink::statusChanged, this, &ReceiverController::motorStatusChanged);
    connect(&motor_, &MotorUdpLink::acknowledgementChanged, this, &ReceiverController::lastAckChanged);
}

bool ReceiverController::start(QString &error)
{
    if (!camera_.start(error)) return false;
    cameraRunning_ = true;
    if (!gps_.start(error)) return false;
    if (!motor_.start(error)) return false;
    return true;
}

void ReceiverController::startCamera()
{
    QString error;
    if (!camera_.start(error)) {
        lastError_ = error;
        emit lastErrorChanged();
        emit errorOccurred(error);
        return;
    }
    cameraRunning_ = true;
    cameraPaused_ = false;
    camera_.setPaused(false);
    emit cameraControlsChanged();
}

void ReceiverController::stopCamera()
{
    camera_.stop();
    cameraRunning_ = false;
    cameraPaused_ = false;
    cameraImage_ = {};
    ++cameraRevision_;
    emit cameraImageChanged();
    emit cameraControlsChanged();
}

void ReceiverController::toggleCameraPause()
{
    if (!cameraRunning_) return;
    cameraPaused_ = !cameraPaused_;
    camera_.setPaused(cameraPaused_);
    emit cameraControlsChanged();
}
