# Storage I/O Scheduler - Linux-native storage scheduling simulator and benchmarking utility.
# Copyright (C) 2025-2027 Joyprakash Kalita
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License along
# with this program; if not, write to the Free Software Foundation, Inc.,
# 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
#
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
