cmake_minimum_required(VERSION 2.6)
project(game_text C)
include(CTest)
enable_testing()

link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
add_executable(game_text game_text.c)
target_link_libraries(game_text game)
add_executable(game_test_rmohammadi game_test_rmohammadi.c )
target_link_libraries(game_test_rmohammadi game)

add_test(test_rmohammadi_dummy ./game_test_rmohammadi dummy)


