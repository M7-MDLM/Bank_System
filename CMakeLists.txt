cmake_minimum_required(VERSION 3.20)
project(BankSystem CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
     frontend/*.cpp
     backend/*.cpp
     shared/*.cpp)

add_executable(bank_system main.cpp ${SOURCES})
target_include_directories(bank_system PRIVATE ${CMAKE_SOURCE_DIR})

target_precompile_headers(bank_system PRIVATE <iostream> <string> <vector> <iomanip> <functional>)
