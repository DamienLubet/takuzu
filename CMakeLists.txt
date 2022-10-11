cmake_minimum_required(VERSION 2.6)
project(game_text C)

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
<<<<<<< HEAD
add_executable(game_text game_text.c) 
=======
add_executable(game_text game_text.c)

target_link_libraries(game_text fgame)
add_library(fgame game_text.c)
link_directories(${CMAKE_SOURCE_DIR})
>>>>>>> 6ea54f269144b6e227f62234b7472b4f04153dcb
