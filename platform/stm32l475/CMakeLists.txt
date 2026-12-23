add_library(platform_stm32l475 OBJECT
    src/stm32l4xx_it.c
    src/stm32l4xx_hal_msp.c
    src/SEGGER_SYSVIEW_Config_RTOS.c
    src/system_stm32l4xx.c
    src/syscalls.c
    src/sysmem.c
    startup/startup_stm32l475vgtx.s
)

target_include_directories(platform_stm32l475 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(platform_stm32l475 PUBLIC
    stm32_hal
    kernel
    segger_rtt
    segger_systemview
)

target_compile_definitions(platform_stm32l475 PUBLIC
    USE_HAL_DRIVER
    STM32L475xx
)