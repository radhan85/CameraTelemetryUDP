add_executable(CameraPacketTest
    SharedTests/CameraPacketTest.cpp
)

target_link_libraries(CameraPacketTest PRIVATE SharedProtocol)

add_test(NAME CameraPacketTest COMMAND CameraPacketTest)


add_executable(JpegPacketizerTest
    SharedTests/JpegPacketizerTest.cpp
)

target_link_libraries(JpegPacketizerTest PRIVATE SharedProtocol)

add_test(NAME JpegPacketizerTest COMMAND JpegPacketizerTest)

add_executable(ProtocolExtendedTest SharedTests/ProtocolExtendedTest.cpp)
target_link_libraries(ProtocolExtendedTest PRIVATE SharedProtocol)
add_test(NAME ProtocolExtendedTest COMMAND ProtocolExtendedTest)

add_executable(ReceiverConfigTest ../ReceiverApp/ReceiverConfig.cpp ../ReceiverApp/ReceiverConfig.h SharedTests/ReceiverConfigTest.cpp)
target_include_directories(ReceiverConfigTest PRIVATE ../ReceiverApp)
target_link_libraries(ReceiverConfigTest PRIVATE Qt6::Core Qt6::Network)
add_test(NAME ReceiverConfigTest COMMAND ReceiverConfigTest)

add_executable(CameraUdpReceiverControlTest
    ../ReceiverApp/network/CameraUdpReceiver.cpp
    ../ReceiverApp/network/CameraUdpReceiver.h
    SharedTests/CameraUdpReceiverControlTest.cpp
)
target_include_directories(CameraUdpReceiverControlTest PRIVATE ../ReceiverApp ../Shared/include)
target_link_libraries(CameraUdpReceiverControlTest PRIVATE Qt6::Core Qt6::Network Qt6::Gui SharedProtocol)
add_test(NAME CameraUdpReceiverControlTest COMMAND CameraUdpReceiverControlTest)
