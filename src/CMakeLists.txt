cmake_minimum_required(VERSION 3.17)
project(scoped_thread)
set(SOURCES ./event_handler.cpp)
add_executable(event_handler ${SOURCES})
