cmake_minimum_required(VERSION 4.4)

project(
    hwmonitor
    VERSION 1.0
    DESCRIPTION "Lightweight hardware discovery tool for GNU/Linux systems"
    LANGUAGES C CXX
)

include(FetchContent)

FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
  GIT_TAG v7.0.3
)
FetchContent_MakeAvailable(ftxui)

add_executable(hwmonitor
    src/hwmonitor.c
    src/display.c
    src/serial.c
    src/theme.c
    src/util.c
    src/json.c
    src/api/groq.c
    src/api/http.c
    src/linux/file.c
    src/linux/io.c
    src/linux/hardware/battery.c
    src/linux/hardware/cpu.c
    src/linux/hardware/gpu.c
    src/linux/hardware/mainboard.c
    src/linux/hardware/network.c
    src/linux/hardware/os.c
    src/linux/hardware/ram.c
    src/linux/hardware/storage.c
    src/tui/tui_main.cpp
    vendor/cJSON/cJSON.c
)

find_package(CURL REQUIRED)

target_include_directories(hwmonitor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/tui
    ${CMAKE_CURRENT_SOURCE_DIR}/src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/src/linux
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/cJSON
)

target_link_libraries(hwmonitor PRIVATE
    CURL::libcurl
    ftxui::screen
    ftxui::dom
    ftxui::component
)
