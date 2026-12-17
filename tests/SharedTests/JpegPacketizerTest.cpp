#include "protocol/JpegPacketizer.h"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

int main()
{
    std::vector<uint8_t> jpeg(3000);

    for (std::size_t i = 0; i < jpeg.size(); ++i)
        jpeg[i] = static_cast<uint8_t>(i % 256);

    Protocol::UdpPacketList packets;

    assert(Protocol::packetizeJpegFrame(
        jpeg, 100, 123456, packets
    ));

    // Expected JPEG chunks: 1180 + 1180 + 640.
    assert(packets.size() == 3);

    const uint16_t expectedSizes[] = {1180, 1180, 640};

    std::vector<uint8_t> reconstructed;

    for (std::size_t i = 0; i < packets.size(); ++i)
    {
        Protocol::CameraPacketHeader header{};

        assert(Protocol::decodeCameraHeader(
            packets[i].data(),
            packets[i].size(),
            header
        ));

        assert(header.frameId == 100);
        assert(header.chunkIndex == i);
        assert(header.totalChunks == 3);
        assert(header.timestamp == 123456);
        assert(header.payloadLength == expectedSizes[i]);

        assert(packets[i].size() ==
               Protocol::CAMERA_HEADER_SIZE + expectedSizes[i]);

        reconstructed.insert(
            reconstructed.end(),
            packets[i].begin() + Protocol::CAMERA_HEADER_SIZE,
            packets[i].end()
        );
    }

    // Confirm that no JPEG data was lost.
    assert(reconstructed == jpeg);

    // Empty JPEG must be rejected.
    std::vector<uint8_t> emptyJpeg;

    assert(!Protocol::packetizeJpegFrame(
        emptyJpeg, 101, 123457, packets
    ));

    std::cout << "JPEG packetizer tests passed!\n";

    return 0;
}