# CameraTelemetryUDP

Two C++17 applications share the camera and motor packet implementation. The camera sender uses OpenCV and Qt Network; the receiver uses Qt Network and Qt Quick/QML. GPS NMEA input and JSON UDP telemetry use Qt SerialPort and Qt Network.

## Build and test

Dependencies: CMake 3.20+, Qt 6 (Core, Network, SerialPort, Quick, Qml), and OpenCV 4 (core, imgproc, imgcodecs, videoio).

```sh
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Run

Receiver laptop (camera UDP 5004, GPS UDP 5005):

```sh
./build/ReceiverApp/ReceiverApp
```

Optional receiver port arguments: `ReceiverApp [camera-port] [gps-port]`.

Sensor laptop, using `config/sensorservice.json`:

```sh
./build/SensorService/SensorService --config config/sensorservice.json
```

Pass `--receiver 192.168.x.y` with the receiver laptop's LAN address. Set `receiver_ip` in the JSON file for persistent configuration. Configure `camera_device` as a V4L2 index or path; default `0` is intentionally conservative because device numbering varies. Set resolution and FPS in the file or override with `--width`, `--height`, and `--fps`. The sender always JPEG-encodes OpenCV BGR frames.

To test simulated GPS without hardware, set `gps_simulated` to `true` in the configuration or pass `--gps-simulated true`. For real NMEA, set `gps_serial_port` and the confirmed `gps_baud`; the service consumes checksummed GGA sentences. The default baud is an example only and must be checked against the module.

## Localhost motor simulation

The paired project `CameraTelemetrySensor` can run its explicit `motor_simulation_enabled` mode for software testing. With the receiver's `sensor_ip` set to `127.0.0.1`, explicitly pressing Left, Right, or Stop sends the existing CRC-protected UDP packet to localhost. The simulator logs the requested direction and replies with ACK status 1, meaning **accepted by simulator only**. No physical motor is driven or claimed to have moved. See the Laptop 2 project README for its config and test instructions.

For a camera test, start ReceiverApp first, set the sender's `receiver_ip` to its LAN IP, then start SensorService. Check firewall rules for UDP 5004 and 5005. Both machines must be on a reachable network.

## Status

- Implemented and tested: shared 20-byte camera header, packetization, bounded out-of-order frame reassembly/duplicate handling/expiry, NMEA GGA parser, motor packet CRC/validation, application compilation, and three CTest targets.
- Implemented but not hardware-tested: camera capture/display and GPS UART/UDP sender/receiver. This environment build does not verify a real webcam, a two-host stream, or QML runtime display.
- Pending hardware information: GPS model, serial format/baud and wiring; motor controller model, UART format, electrical interface and failsafe semantics. Physical motor communication is intentionally not activated.

See `docs/ARCHITECTURE.md`, `docs/PROTOCOL.md`, and `docs/HARDWARE_INTERFACES.md`.
