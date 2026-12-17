# Protocols

Transport is UDP/IPv4. Default ports: camera 5004, GPS telemetry 5005, proposed motor commands 5006, acknowledgements 5007.

## Camera

Version 1 preserves the 20-byte `CTVD` header: magic (4), version (1), flags (1), frame ID (4), chunk index (2), total chunks (2), timestamp ms (4), payload length (2). Multi-byte values are big-endian. Datagram maximum is 1200 bytes, JPEG payload maximum 1180. Flags must be zero. The receiver rejects malformed lengths and unsupported headers, allows out-of-order/duplicate chunks, and bounds memory and incomplete-frame lifetime.

## GPS JSON

UDP 5005 carries JSON with `type=gps_telemetry`, `version=1`, latitude/longitude in degrees, altitude_m, fix_quality, satellite_count, timestamp_ms, sequence, and data_source (`gps_sensor` or `gps_simulated`). The parser currently supports checksum-validated NMEA GGA sentences.

## Proposed motor packet

The 12-byte documented shape is magic AA, version 1, type (command 1/ACK 2), direction/status, command ID u32, RPM u16, CRC-16/CCITT-FALSE over bytes 0–9. Integers are big-endian. Code validates this format and rejects invalid direction, RPM, and CRC. It does not forward commands, enforce runtime command timeout, or claim physical ACK/execution; safe behavior cannot be completed without the controller's verified interface and failsafe specification.
