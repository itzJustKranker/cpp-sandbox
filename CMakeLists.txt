cmake_minimum_required(VERSION 4.2)
project(Sandbox)

set(CMAKE_CXX_STANDARD 23)

add_executable(Sandbox main.cpp
        game.cpp)

enable_testing()

add_executable(SandboxTests tests.cpp
        game.cpp)
add_test(NAME SandboxTests COMMAND SandboxTests)
