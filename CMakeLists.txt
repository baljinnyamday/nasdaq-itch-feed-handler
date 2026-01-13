cmake_minimum_required(VERSION 3.20)
project(itch_feed_handler VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type defaults to Release
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
if(MSVC)
    add_compile_options(/O2 /W4)
else()
    # Release flags: aggressive optimization
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -DNDEBUG")
    # Debug flags
    set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g")
    # Common flags
    add_compile_options(-Wall -Wextra -Wpedantic -pthread)
endif()

# Sanitizer option
option(SANITIZE "Enable AddressSanitizer and UBSan" OFF)
if(SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

# Include directories
include_directories(include)

# Main library (header-only for now, can add sources later)
add_library(itch_lib INTERFACE)
target_include_directories(itch_lib INTERFACE include)

# Main executable
add_executable(itch_engine src/main.cpp)
target_link_libraries(itch_engine PRIVATE itch_lib)

# Testing
option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    
    # Fetch GoogleTest
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    
    # Test executable
    add_executable(itch_tests
        tests/test_main.cpp
        tests/test_structs.cpp
        tests/test_utils.cpp
    )
    target_link_libraries(itch_tests PRIVATE itch_lib GTest::gtest_main)
    
    include(GoogleTest)
    gtest_discover_tests(itch_tests)
endif()
