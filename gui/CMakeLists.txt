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
