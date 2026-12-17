#include "protocol/CameraPacketCodec.h"

#include <cassert>
#include <iostream>

int main()
{
    Protocol::CameraPacketHeader original{};

    original.magic[0] = 'C';
    original.magic[1] = 'T';
    original.magic[2] = 'V';
    original.magic[3] = 'D';

    original.version = 1;
    original.flags = 0;
    original.frameId = 0x12345678;
    original.chunkIndex = 2;
    original.totalChunks = 5;
    original.timestamp = 0x01020304;
    original.payloadLength = 100;

    // Encode header into 20 bytes.
    auto bytes = Protocol::encodeCameraHeader(original);

    assert(bytes.size() == 20);

    // Verify big-endian encoding.
    assert(bytes[6] == 0x12);
    assert(bytes[7] == 0x34);
    assert(bytes[8] == 0x56);
    assert(bytes[9] == 0x78);

    // Decode the header.
    Protocol::CameraPacketHeader decoded{};

    // Create a complete packet: 20-byte header + 100-byte payload.
std::array<uint8_t, 120> packet{};

for (std::size_t i = 0; i < bytes.size(); ++i)
{
    packet[i] = bytes[i];
}

bool success = Protocol::decodeCameraHeader(
    packet.data(),
    packet.size(),
    decoded
);

    assert(success);

    // Verify decoded values.
    assert(decoded.frameId == original.frameId);
    assert(decoded.chunkIndex == original.chunkIndex);
    assert(decoded.totalChunks == original.totalChunks);
    assert(decoded.timestamp == original.timestamp);
    assert(decoded.payloadLength == original.payloadLength);

    // Verify invalid magic is rejected.
    auto invalidPacket = packet;
invalidPacket[0] = 'X';

assert(!Protocol::decodeCameraHeader(
    invalidPacket.data(),
    invalidPacket.size(),
    decoded
));

// Verify unsupported flags are rejected.
auto invalidFlagsPacket = packet;
invalidFlagsPacket[5] = 0x01;

assert(!Protocol::decodeCameraHeader(
    invalidFlagsPacket.data(),
    invalidFlagsPacket.size(),
    decoded
));

 // Verify unsupported protocol versions are rejected.
auto invalidVersionPacket = packet;
invalidVersionPacket[4] = 0x02;

assert(!Protocol::decodeCameraHeader(
    invalidVersionPacket.data(),
    invalidVersionPacket.size(),
    decoded
));

    std::cout << "Camera packet codec tests passed!\n";

    return 0;
}