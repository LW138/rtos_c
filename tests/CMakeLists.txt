add_library(rtos_tests STATIC
    src/test_delay.c
    src/test_message_queue.c
    src/test_mqtt.c
    src/test_mutex.c
    src/test_scheduling.c
    src/test_semaphore.c
    src/test_wifi_connection.c
)

target_include_directories(rtos_tests PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(rtos_tests PUBLIC
    kernel
    middleware_mqtt
    driver_wifi
    platform_stm32l475
    segger_rtt
    segger_systemview
)