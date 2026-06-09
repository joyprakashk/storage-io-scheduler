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
# CLI Application
# Production-grade command-line interface

add_executable(storage-scheduler
    main.cpp
)

target_link_libraries(storage-scheduler PRIVATE
    scheduler_core
)

target_compile_options(storage-scheduler PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>
)

# Install targets
install(TARGETS storage-scheduler
    RUNTIME DESTINATION bin
)
