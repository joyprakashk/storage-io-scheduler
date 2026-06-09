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
# Qt6 Desktop GUI
# Lightweight visualization layer above CLI core


set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

add_executable(storage-scheduler-gui
    main.cpp
    MainWindow.cpp
    MainWindow.h
    BenchmarkWidget.cpp
    BenchmarkWidget.h
    SeekGraphWidget.cpp
    SeekGraphWidget.h
)

target_link_libraries(storage-scheduler-gui PRIVATE
    scheduler_core
    Qt6::Widgets
    Qt6::Charts
)

target_compile_options(storage-scheduler-gui PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>
)

# Windows-specific settings
if(WIN32)
    set_target_properties(storage-scheduler-gui PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# Install targets
install(TARGETS storage-scheduler-gui
    RUNTIME DESTINATION bin
)
