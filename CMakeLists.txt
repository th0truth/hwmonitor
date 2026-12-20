cmake_minimum_required(VERSION 3.25)

project(
    hwmonitor
    VERSION 1.0
    DESCRIPTION "Lightweight hardware discovery tool for GNU/Linux systems"
    LANGUAGES C CXX
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)

option(ENABLE_TUI "Build with FTXUI dashboard" ON)

find_package(CURL REQUIRED)

if(ENABLE_TUI)
    include(FetchContent)

    set(FTXUI_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
        GIT_TAG v7.0.3
    )

    FetchContent_MakeAvailable(ftxui)
endif()

add_library(hwmonitor_core STATIC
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
    vendor/cJSON/cJSON.c
)

target_include_directories(hwmonitor_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/src/linux
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/cJSON
)

target_link_libraries(hwmonitor_core PUBLIC
    CURL::libcurl
)

add_executable(hwmonitor
    src/hwmonitor.c
)

target_link_libraries(hwmonitor PRIVATE
    hwmonitor_core
)

if(ENABLE_TUI)
    add_executable(hwmonitor-tui
        src/tui/hwmonitor_tui.cpp
        src/tui/dashboard.cpp
        src/tui/util.cpp
        src/tui/sampler.cpp
    )

    target_include_directories(hwmonitor-tui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/tui
    )

    target_link_libraries(hwmonitor-tui PRIVATE
        hwmonitor_core
        ftxui::screen
        ftxui::dom
        ftxui::component
    )
endif()

# install globally

include(GNUInstallDirs)

install(TARGETS hwmonitor
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(ENABLE_TUI AND TARGET hwmonitor-tui)
    install(TARGETS hwmonitor-tui
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
endif()

enable_testing()

foreach(t test_format_size test_parse_arguments)
    add_executable(${t} tests/${t}.c tests/test_support.c src/util.c)
    target_include_directories(${t} PRIVATE include)
    target_compile_options(${t} PRIVATE -UNDEBUG)
    add_test(NAME ${t} COMMAND ${t})
endforeach()

