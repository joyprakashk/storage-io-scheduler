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
