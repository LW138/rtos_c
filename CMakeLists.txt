# Toolchain Einstellungen
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_AR arm-none-eabi-ar)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_OBJDUMP arm-none-eabi-objdump)
set(SIZE arm-none-eabi-size)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

cmake_minimum_required(VERSION 3.31)
project(RTOS C CXX ASM)

# Standards
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

# Compiler Optionen
set(MCU_FLAGS -mcpu=cortex-m4 -mthumb -mthumb-interwork)
set(COMMON_FLAGS -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
add_compile_options(${MCU_FLAGS} ${COMMON_FLAGS})
add_compile_options($<$<COMPILE_LANGUAGE:ASM>:-x$<SEMICOLON>assembler-with-cpp>)

# Build-Typen
if ("${CMAKE_BUILD_TYPE}" STREQUAL "Release")
    add_compile_options(-Ofast)
elif ("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo")
    add_compile_options(-Ofast -g)
elif ("${CMAKE_BUILD_TYPE}" STREQUAL "MinSizeRel")
    add_compile_options(-Os)
else ()
    add_compile_options(-Og -g)
endif ()

# Includes
set(PROJECT_INCLUDES
    Core/Inc
    Drivers/STM32L4xx_HAL_Driver/Inc
    Drivers/STM32L4xx_HAL_Driver/Inc/Legacy
    Drivers/CMSIS/Device/ST/STM32L4xx/Include
    Drivers/CMSIS/Include
    SystemView/SEGGER
    MQTTPacket/Inc
    RTT/Config
    RTT/RTT
    RTT/Syscalls
    SystemView/Config
    SystemView/SYSVIEW
    WiFi/Inc
    MQTTClient-C/Inc
)
include_directories(${PROJECT_INCLUDES})

# Defines
set(PROJECT_DEFINES
    -DDEBUG
    -DSEGGER_RTT_ENABLE
    -DUSE_HAL_DRIVER
    -DSEGGER_SYSVIEW_ENABLE
    -DSTM32L475xx
)
add_definitions(${PROJECT_DEFINES})

# Quellen
file(GLOB_RECURSE SOURCES
    "Core/*.*"
    "Drivers/*.*"
    "MQTTClient-C/*.*"
    "MQTTPacket/*.*"
    "RTT/*.*"
    "SystemView/*.*"
    "WiFi/*.*"
)

# Linker Script
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/STM32L475VGTX_FLASH.ld)
add_link_options(-Wl,-gc-sections,--print-memory-usage,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map)
add_link_options(${MCU_FLAGS})
add_link_options(-T ${LINKER_SCRIPT})

# Executable
add_executable(${PROJECT_NAME}.elf ${SOURCES} ${LINKER_SCRIPT})

# Output Formate
set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.hex)
set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.bin)
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${HEX_FILE}
    COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}.elf> ${BIN_FILE}
    COMMENT "Building ${HEX_FILE}\nBuilding ${BIN_FILE}")
