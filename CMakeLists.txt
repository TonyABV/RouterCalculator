cmake_minimum_required(VERSION 3.21)

project(RouterCalculator LANGUAGES CXX)

add_executable(RouterCalculator
    RouterCalculator.cpp
    RouterCalculator.h
    Socket.h
    Worker.h
    Worker.cpp)

set_target_properties(RouterCalculator PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)