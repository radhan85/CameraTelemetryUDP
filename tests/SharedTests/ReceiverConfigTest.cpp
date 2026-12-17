#include "ReceiverConfig.h"

#include <QFile>
#include <QTemporaryFile>
#include <cassert>

int main()
{
    QTemporaryFile file;
    assert(file.open());
    file.write(R"({"bind_address":"0.0.0.0","camera_port":5004,"gps_port":5005,"sensor_ip":"127.0.0.1","motor_command_port":5006,"motor_ack_port":5007,"motor_commands_enabled":true,"motor_simulation_mode":true,"camera_timeout_ms":2000,"gps_stale_ms":5000,"motor_ack_timeout_ms":1000})");
    file.flush();
    ReceiverConfig config;
    QString error;
    assert(ReceiverConfig::load(file.fileName(), config, error));
    assert(config.bindAddress == QStringLiteral("0.0.0.0"));
    assert(config.cameraPort == 5004 && config.gpsPort == 5005);
    assert(config.sensorAddress == QStringLiteral("127.0.0.1"));
    assert(config.motorCommandsEnabled);
    assert(config.motorSimulationMode);

    file.resize(0);
    file.write(R"({"bind_address":"localhost"})");
    file.flush();
    assert(!ReceiverConfig::load(file.fileName(), config, error));

    file.resize(0);
    file.write(R"({"bind_address":"0.0.0.0","sensor_ip":"::1","motor_commands_enabled":true})");
    file.flush();
    assert(!ReceiverConfig::load(file.fileName(), config, error));
}
