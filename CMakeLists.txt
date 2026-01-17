cmake_minimum_required(VERSION 3.14)
project(memlloc VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Library sources
set(MEMLLOC_SOURCES
    src/freelist.cpp
    src/slab.cpp
    src/thread_cache.cpp
    src/melloc.cpp
)

# Create the library
add_library(memlloc STATIC ${MEMLLOC_SOURCES})

target_include_directories(memlloc PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Link pthread for thread_local and std::thread
find_package(Threads REQUIRED)
target_link_libraries(memlloc PUBLIC Threads::Threads)

# Build the example
add_executable(memlloc_demo examples/main.cpp)
target_link_libraries(memlloc_demo PRIVATE memlloc)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(memlloc PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(memlloc_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()
