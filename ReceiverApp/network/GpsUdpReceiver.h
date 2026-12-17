#pragma once

#include "../ReceiverConfig.h"
#include <QObject>
#include <QTimer>
#include <QUdpSocket>

struct GpsTelemetry {
    double latitude = 0;
    double longitude = 0;
    double altitudeM = 0;
    int fixQuality = 0;
    int satelliteCount = 0;
    qint64 timestampMs = 0;
    qint64 sequence = 0;
    QString source;
};

class GpsUdpReceiver : public QObject {
    Q_OBJECT
public:
    explicit GpsUdpReceiver(const ReceiverConfig &config, QObject *parent = nullptr);
    bool start(QString &error);

signals:
    void telemetryReceived(const GpsTelemetry &telemetry);
    void statusChanged(const QString &status);
    void invalidDatagram(const QString &reason);

private slots:
    void readPendingDatagrams();
    void refreshStaleStatus();

private:
    bool decode(const QByteArray &bytes, GpsTelemetry &telemetry, QString &error) const;
    ReceiverConfig config_;
    QUdpSocket socket_;
    QTimer staleTimer_;
    qint64 lastReceivedAtMs_ = -1;
    qint64 lastSequence_ = -1;
    quint64 invalidCount_ = 0;
    GpsTelemetry latest_;
};
