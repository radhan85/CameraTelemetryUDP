add_executable(SensorService main.cpp)
target_link_libraries(SensorService PRIVATE SharedProtocol Qt6::Core Qt6::Network Qt6::SerialPort ${OpenCV_LIBS})
target_include_directories(SensorService PRIVATE ${OpenCV_INCLUDE_DIRS})
