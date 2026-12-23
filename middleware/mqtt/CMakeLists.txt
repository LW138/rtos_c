add_library(middleware_mqtt STATIC
    src/mqtt.c
    src/network.c
)

target_include_directories(middleware_mqtt PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(middleware_mqtt
    PUBLIC
    mqtt_client
    PRIVATE
    mqtt_packet
    driver_wifi
    kernel
    stm32_hal
    segger_rtt
    segger_systemview
)