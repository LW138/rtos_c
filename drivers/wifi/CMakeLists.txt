file(GLOB WIFI_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c
)

add_library(driver_wifi STATIC ${WIFI_SOURCES})

target_include_directories(driver_wifi PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(driver_wifi PUBLIC
    stm32_hal
)