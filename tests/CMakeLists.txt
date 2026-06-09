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
# Test Suite

add_executable(test_suite
    test_suite.cpp
)


target_link_libraries(test_suite PRIVATE
    scheduler_core
)

target_compile_options(test_suite PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>
)

# Add test
enable_testing()
add_test(NAME AllTests COMMAND test_suite)
