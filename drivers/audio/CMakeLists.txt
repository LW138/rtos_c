add_library(driver_audio STATIC
    src/audio.c
)

target_include_directories(driver_audio PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(driver_audio PRIVATE
    stm32_hal
    segger_rtt
    segger_systemview
)