#pragma once

#include <QString>

struct ReceiverConfig {
    QString bindAddress = "0.0.0.0";
    quint16 cameraPort = 5004;
    quint16 gpsPort = 5005;
    QString sensorAddress;
    quint16 motorCommandPort = 5006;
    quint16 motorAckPort = 5007;
    int cameraTimeoutMs = 2000;
    int gpsStaleMs = 5000;
    int motorAckTimeoutMs = 1000;
    bool motorCommandsEnabled = false;
    bool motorSimulationMode = false;
    QString logLevel = "info";

    static bool load(const QString &path, ReceiverConfig &config, QString &error);
};
