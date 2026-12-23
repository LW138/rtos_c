cmake_minimum_required(VERSION 3.22)

project(audio_rtos
    VERSION 1.0
    LANGUAGES C ASM
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(
    -mcpu=cortex-m4
    -mthumb
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
)

add_link_options(
    -mcpu=cortex-m4
    -mthumb
    -Wl,--gc-sections
)

# Build configuration
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-Og -g3)
else()
    add_compile_options(-O2)
endif()

# Subdirectories
add_subdirectory(third_party)
add_subdirectory(kernel)
add_subdirectory(platform/stm32l475)
add_subdirectory(drivers)
add_subdirectory(middleware)
add_subdirectory(app)

option(BUILD_TESTS "Build RTOS tests" ON)

if(BUILD_TESTS)
    add_subdirectory(tests)
    target_link_libraries(firmware PRIVATE rtos_tests)
    target_compile_definitions(firmware PRIVATE RTOS_ENABLE_TESTS)
endif()

# Linker script
target_link_options(firmware PRIVATE
    -T${CMAKE_SOURCE_DIR}/linker/STM32L475VGTX_FLASH.ld
    -Wl,-Map=${CMAKE_BINARY_DIR}/firmware.map
    --specs=nano.specs
    --specs=nosys.specs
)
