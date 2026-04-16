# CMakeLists.txt - Basic CMake configuration
#
# CMake generates platform-specific build files
# (Makefiles on Linux, Visual Studio projects on Windows, etc.)
# using https://oneuptime.com/blog/post/2026-01-15-configure-c-cpp-development-ubuntu/view#build-systems-make-and-cmake

# Minimum CMake version required
# 3.16+ recommended for modern features
cmake_minimum_required(VERSION 3.16)

# Project name, version, and languages
# VERSION allows you to access PROJECT_VERSION later
project(Tutorial_Sockets
    VERSION 0.0.1
    DESCRIPTION "A tutorial on sockets"
    LANGUAGES C CXX
)

# Set C++ standard globally for the project
# CMAKE_CXX_STANDARD_REQUIRED ensures the  standard is enforced
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # Don't use compiler-specific extensions

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Set default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Add compiler warnings
# Different compilers use different flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Define the executables and its source files
add_executable(server src/server.cpp)
add_executable(client src/client.cpp)

# Add include directories
# PUBLIC means dependent targets also get these includes
target_include_directories(server PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_include_directories(client PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Print configuration information
message(STATUS "Project: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")