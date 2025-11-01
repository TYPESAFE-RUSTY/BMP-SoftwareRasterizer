# not using assets folder so assets from examples folder 
# will have to be copied manually to build folder when using 
# make or visual studio.
cmake_minimum_required(VERSION 3.13)
set(cmake_cxx_standard 17)
project(main)
include_directories(${CMAKE_SOURCE_DIR}/include)
file(GLOB SOURCES src/*.cpp)
add_executable(main ${SOURCES} src/main.cpp)
