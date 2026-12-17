#include "protocol/JpegFrameReassembler.h"
#include "protocol/JpegPacketizer.h"
#include "protocol/GpsNmea.h"
#include "protocol/MotorPacket.h"
#include <cassert>
int main(){
 std::vector<uint8_t> jpeg(2400,0x5a);Protocol::UdpPacketList packets;assert(Protocol::packetizeJpegFrame(jpeg,9,44,packets));Protocol::JpegFrameReassembler r;
 assert(!r.accept(packets[1].data(),packets[1].size()));assert(!r.accept(packets[1].data(),packets[1].size()));assert(!r.accept(packets[0].data(),packets[0].size()));auto complete=r.accept(packets[2].data(),packets[2].size());assert(complete&&*complete==jpeg);
 Protocol::GpsFix fix;assert(Protocol::parseNmea("$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47",fix));assert(fix.valid&&fix.satellites==8);assert(!Protocol::parseNmea("$GPGGA,broken*00",fix));
 Protocol::MotorPacket m{1,1,0x12345678,60},decoded;auto bytes=Protocol::encodeMotorPacket(m);assert(Protocol::decodeMotorPacket(bytes.data(),bytes.size(),decoded));assert(decoded.commandId==m.commandId);bytes[4]^=1;assert(!Protocol::decodeMotorPacket(bytes.data(),bytes.size(),decoded));
 Protocol::MotorPacket invalid{1,1,7,55};auto invalidBytes=Protocol::encodeMotorPacket(invalid);assert(!Protocol::decodeMotorPacket(invalidBytes.data(),invalidBytes.size(),decoded));
 Protocol::MotorPacket ack{2,1,0x12345678,0};auto ackBytes=Protocol::encodeMotorPacket(ack);assert(Protocol::decodeMotorPacket(ackBytes.data(),ackBytes.size(),decoded)&&decoded.type==2);
}
