add_executable(firmware
    src/main.c
    src/app_tasks.c
    src/audio_pipeline.c
)

target_include_directories(firmware PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(firmware PRIVATE
    kernel
    platform_stm32l475
    driver_audio
    driver_wifi
    middleware_mqtt
    segger_rtt
    segger_systemview
)

# Output files
add_custom_command(TARGET firmware POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex
        $<TARGET_FILE:firmware>
        ${CMAKE_BINARY_DIR}/firmware.hex

    COMMAND ${CMAKE_OBJCOPY} -O binary
        $<TARGET_FILE:firmware>
        ${CMAKE_BINARY_DIR}/firmware.bin

    COMMENT "Generating HEX and BIN files"
)