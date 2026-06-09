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
