cmake_minimum_required(VERSION 3.30)
project(ddd)
set(CMAKE_CXX_STANDARD 17)


# First, tell CMake to find the package.
# Conan will install the packages so that CMake can find it:
# Then, link your executable or library with the corresponding package targets:

add_executable(ddd main.cpp)

find_package(tensorflowlite)

target_link_libraries(ddd tensorflow::tensorflowlite)

