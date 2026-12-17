qt_add_executable(ReceiverApp
    main.cpp
    ReceiverConfig.cpp ReceiverConfig.h
    ReceiverController.cpp ReceiverController.h
    network/CameraUdpReceiver.cpp network/CameraUdpReceiver.h
    network/GpsUdpReceiver.cpp network/GpsUdpReceiver.h
    network/MotorUdpLink.cpp network/MotorUdpLink.h
)
qt_add_resources(ReceiverApp "receiver_qml" PREFIX "/" FILES main.qml)
target_link_libraries(ReceiverApp PRIVATE SharedProtocol Qt6::Core Qt6::Network Qt6::Quick Qt6::Qml Qt6::QuickControls2)
