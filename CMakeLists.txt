cmake_minimum_required(VERSION 3.8.0)
project(BlynkMqttLib)

include_directories("${CMAKE_CURRENT_LIST_DIR}/include")

add_compile_options(-g)

add_library(blynkmqtt SHARED ${CMAKE_CURRENT_LIST_DIR}/src/blynkmqtt.c)
target_link_libraries(blynkmqtt PUBLIC mosquitto)