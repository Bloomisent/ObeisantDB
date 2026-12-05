# Specify the minimum CMake version required
cmake_minimum_required(VERSION 3.16)

# Name the project and specify C++
project(ObeisantDB LANGUAGES CXX)

# Set the C++ standard (e.g., C++17 or C++20)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Gets all included source files automatically
file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS "src/isrc/*.cpp")

# Define the executable target and its source files
add_executable(ObeisantDB src/main.cpp ${ALL_SOURCES})
target_include_directories(ObeisantDB PRIVATE src/include)
