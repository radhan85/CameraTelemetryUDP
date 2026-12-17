# Architecture

`Shared/include/protocol` contains header-only protocol code shared by both programs. SensorService captures frames with OpenCV, encodes each BGR frame to JPEG, packetizes it, and sends UDP datagrams. ReceiverApp binds IPv4 wildcard UDP sockets, validates and reassembles camera frames, decodes completed JPEGs with QImage, and updates a Qt Quick image provider. UI and socket/protocol handling are in separate QML and C++ files.

SensorService optionally reads NMEA from a configurable Qt SerialPort and sends documented JSON telemetry. Simulated telemetry is explicitly tagged `gps_simulated`; UART fixes use `gps_sensor`. ReceiverApp validates GPS JSON fields and displays values and source.

The reassembler limits each frame to 8 MiB and eight concurrent frames, drops old frames after 500 ms, rejects inconsistent chunks and tolerates duplicates. Motor code currently validates/encodes the documented packet only. No physical command is forwarded and no motor is enabled pending verified controller information.

Build and launch commands are in README.md. Device indices and network ports are configurable; camera index 0 is used as a portable default because `/dev/video2` cannot be assumed on all hosts.
