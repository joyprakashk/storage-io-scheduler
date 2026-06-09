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
# Core Scheduling Engine Library
# Pure C++17, no UI dependencies

add_library(scheduler_core STATIC
    src/Scheduler.cpp
    src/FCFS.cpp
    src/SSTF.cpp
    src/SCAN.cpp
    src/CSCAN.cpp
    src/Utils.cpp
)


target_include_directories(scheduler_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(scheduler_core PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>
)

# Export for other targets
set(SCHEDULER_CORE_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include PARENT_SCOPE)
