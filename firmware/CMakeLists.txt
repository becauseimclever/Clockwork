cmake_minimum_required(VERSION 3.13)

if (NOT PICO_BOARD)
    set(PICO_BOARD pico2_w CACHE STRING "Pico board")
endif()

if (NOT PICO_SDK_PATH AND DEFINED ENV{PICO_SDK_PATH})
    set(PICO_SDK_PATH "$ENV{PICO_SDK_PATH}")
endif()
if (NOT PICO_SDK_PATH)
    message(FATAL_ERROR "Set PICO_SDK_PATH to the Pico SDK managed by the VS Code extension.")
endif()

include("${PICO_SDK_PATH}/external/pico_sdk_import.cmake")
project(clockwork C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
pico_sdk_init()

set(CLOCKWORK_SOURCES main.c config.c config_parse.c portal.c time_sync.c motion.c
    motion_math.c pin_config.c millisecond_monitor.c)
add_executable(clockwork ${CLOCKWORK_SOURCES})
set_source_files_properties(${CLOCKWORK_SOURCES} PROPERTIES
    COMPILE_OPTIONS "-Wall;-Wextra;-Wpedantic;-Werror"
)
target_include_directories(clockwork PRIVATE "${CMAKE_CURRENT_LIST_DIR}")
set(CLOCKWORK_HARDWARE_CONFIG_HEADER "" CACHE STRING "Optional hardware calibration header")
if (CLOCKWORK_HARDWARE_CONFIG_HEADER)
    file(TO_CMAKE_PATH "${CLOCKWORK_HARDWARE_CONFIG_HEADER}" CLOCKWORK_HARDWARE_HEADER_PATH)
    target_compile_definitions(clockwork PRIVATE
        CLOCKWORK_HARDWARE_CONFIG_HEADER="${CLOCKWORK_HARDWARE_HEADER_PATH}")
endif()
target_link_libraries(clockwork PRIVATE pico_stdlib pico_cyw43_arch_lwip_poll
    pico_rand hardware_flash pico_flash)
pico_enable_stdio_usb(clockwork 1)
pico_enable_stdio_uart(clockwork 0)
pico_add_extra_outputs(clockwork)

# Bench POC with motor, Hall sensors, RTC, and Wi-Fi setup.
add_executable(clockwork_hardware_test hardware_test.c pcf8523.c config.c
    config_parse.c portal.c time_sync.c)
target_include_directories(clockwork_hardware_test PRIVATE "${CMAKE_CURRENT_LIST_DIR}")
set_source_files_properties(hardware_test.c pcf8523.c PROPERTIES
    COMPILE_OPTIONS "-Wall;-Wextra;-Wpedantic;-Werror"
)
target_link_libraries(clockwork_hardware_test PRIVATE pico_stdlib hardware_uart
    hardware_i2c pico_cyw43_arch_lwip_poll pico_rand hardware_flash pico_flash)
pico_enable_stdio_usb(clockwork_hardware_test 1)
pico_enable_stdio_uart(clockwork_hardware_test 0)
pico_add_extra_outputs(clockwork_hardware_test)
