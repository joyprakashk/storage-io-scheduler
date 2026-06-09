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
