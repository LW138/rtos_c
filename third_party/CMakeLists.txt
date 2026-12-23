# CMSIS
add_library(cmsis INTERFACE)

target_include_directories(cmsis INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/cmsis/Core/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/cmsis/Device/ST/STM32L4xx/Include
)

# SEGGER RTT
add_library(segger_rtt STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-rtt/RTT/SEGGER_RTT.c
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-rtt/RTT/SEGGER_RTT_printf.c
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-rtt/RTT/SEGGER_RTT_ASM_ARMv7M.S
)
target_include_directories(segger_rtt PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-rtt/RTT
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-rtt/Config
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-rtt/Syscalls
)

# SEGGER SystemView
add_library(segger_systemview STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-systemview/SYSVIEW/SEGGER_SYSVIEW.c
)
target_include_directories(segger_systemview PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-systemview/SEGGER
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-systemview/SYSVIEW
    ${CMAKE_CURRENT_SOURCE_DIR}/segger-systemview/Config
)
target_link_libraries(segger_systemview PUBLIC segger_rtt)

# STM32 HAL
file(GLOB HAL_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/stm32l4xx-hal/Src/*.c
)

add_library(stm32_hal STATIC ${HAL_SOURCES})

target_include_directories(stm32_hal PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/stm32l4xx-hal/Inc

    # HAL Configuration
    ${PROJECT_SOURCE_DIR}/platform/stm32l475/inc
)
target_link_libraries(stm32_hal PUBLIC cmsis)
target_compile_definitions(stm32_hal PUBLIC
    USE_HAL_DRIVER
    STM32L475xx
)

# MQTTClient-C
file(GLOB MQTT_CLIENT_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/../middleware/third_party/MQTTClient-C/Src/*.c
)

add_library(mqtt_client STATIC ${MQTT_CLIENT_SOURCES})

target_include_directories(mqtt_client PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../middleware/third_party/MQTTClient-C/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../middleware/third_party/MQTTPacket/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../middleware/mqtt/inc/mqtt
)

# MQTTPacket
file(GLOB MQTT_PACKET_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/../middleware/third_party/MQTTPacket/Src/*.c
)

add_library(mqtt_packet STATIC ${MQTT_PACKET_SOURCES})

target_include_directories(mqtt_packet PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../middleware/third_party/MQTTPacket/Inc
)
