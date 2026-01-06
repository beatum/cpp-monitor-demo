cmake_minimum_required(VERSION 3.20)
project(cpp-monitor-demo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library with the monitor implementation
add_library(monitor INTERFACE)
target_include_directories(monitor INTERFACE ${PROJECT_SOURCE_DIR}/include)

# Demo executable
add_executable(monitor_demo
    src/main.cpp
)
target_link_libraries(monitor_demo PRIVATE monitor)

# Threads
find_package(Threads REQUIRED)
target_link_libraries(monitor_demo PRIVATE Threads::Threads)

# Warnings
if (MSVC)
    target_compile_options(monitor_demo PRIVATE /W4)
else()
    target_compile_options(monitor_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Install (optional)
install(TARGETS monitor_demo RUNTIME DESTINATION bin)
