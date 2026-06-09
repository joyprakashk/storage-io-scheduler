cmake_minimum_required(VERSION 3.16)
project(StorageIOScheduler VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_GUI "Build Qt GUI application" ON)
option(BUILD_CLI "Build CLI application" ON)
option(BUILD_TESTS "Build test suite" ON)

# Core library (no UI dependencies)
add_subdirectory(core)

# CLI application
if(BUILD_CLI)
    add_subdirectory(cli)
endif()

# Qt GUI application
if(BUILD_GUI)
    find_package(Qt6 COMPONENTS Widgets Charts QUIET)
    if(Qt6_FOUND)
        add_subdirectory(gui)
    else()
        message(WARNING "Qt6 not found. Skipping GUI build.")
    endif()
endif()

# Tests
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
