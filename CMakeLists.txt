cmake_minimum_required(VERSION 2.6)
project(game_text C)
include(CTest)
enable_testing()

link_directories(${CMAKE_SOURCE_DIR})

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
add_executable(game_text game_text.c)
target_link_libraries(game_text game)


add_executable(game_test_dboujnane game_test_dboujnane.c)
add_executable(game_test_rmohammadi game_test_rmohammadi.c )
add_executable(game_test_dlubet game_test_dlubet.c )


target_link_libraries(game_test_rmohammadi game)
target_link_libraries(game_test_dboujnane game)
target_link_libraries(game_test_dlubet game)


add_test(test_rmohammadi_dummy ./game_test_rmohammadi dummy)
add_test(test_dboujnane_dummy ./game_test_dboujnane dummy)
add_test(test_dlubet_dummy ./game_test_dlubet dummy)

