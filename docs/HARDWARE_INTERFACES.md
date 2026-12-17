# Hardware interfaces

## Camera

SensorService accepts an OpenCV camera index or device path (`--camera`), with 640×480 at 30 FPS defaults. The default index is 0; choose the actual device on each laptop. Frames are JPEG encoded in software before sending, regardless of whether the capture backend reports MJPEG.

## GPS

Set `gps_serial_port` and `gps_baud` in `config/sensorservice.json`, or use `--gps-device` and `--gps-baud`. The expected input is checksummed NMEA GGA. The GPS module, baud rate, logic voltage, and wiring remain unconfirmed; the configured baud is a placeholder. Prefer a persistent `/dev/serial/by-id/` path when available. `--gps-simulated true` runs without GPS hardware.

## Motors

Ports and packet validation are implemented, but physical motor UART forwarding is disabled. Controller model, UART format, voltage levels, wiring, feedback semantics, and safe-stop requirements must be confirmed before enabling any motor operation.
