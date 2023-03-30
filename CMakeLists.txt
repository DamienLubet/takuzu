cmake_minimum_required(VERSION 2.6)
project(game_text C)
include(CTest)
enable_testing()
## find SDL2
include(SDL2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

set(CMAKE_C_FLAGS "-std=c99 -g -Wall" )
set(CMAKE_C_FLAGS "-Wall -std=c99")            # options de compilation génériques
set(CMAKE_C_FLAGS_DEBUG "-g -O0 --coverage")   # options de compilation en mode Debug
set(CMAKE_C_FLAGS_RELEASE "-O3")               # options de compilation en mode Release


## compilation rules
include_directories(${SDL2_ALL_INC})
add_executable(game_sdl main.c model.c)
target_link_libraries(game_sdl ${SDL2_ALL_LIBS} m game) 

add_executable(game_text game_text.c)
target_link_libraries(game_text game)
add_executable(game_solve game_solve.c)
target_link_libraries(game_solve game)

add_executable(game_test_dboujnane game_test_dboujnane.c)
add_executable(game_test_rmohammadi game_test_rmohammadi.c )
add_executable(game_test_dlubet game_test_dlubet.c )

add_library(game game.c game_aux.c game_ext.c queue.c game_tools.c  )


target_link_libraries(game_test_rmohammadi game)
target_link_libraries(game_test_dboujnane game)
target_link_libraries(game_test_dlubet game)

add_test(test_dboujnane_test_game_play_move ./game_test_dboujnane test_game_play_move)
add_test(test_dboujnane_test_game_default ./game_test_dboujnane test_game_default)
add_test(test_dboujnane_test_game_default_solution ./game_test_dboujnane test_game_default_solution)
add_test(test_dboujnane_test_game_is_over ./game_test_dboujnane test_game_is_over)
add_test(test_dboujnane_test_game_print ./game_test_dboujnane test_game_print)
add_test(test_dboujnane_test_game_restart ./game_test_dboujnane test_game_restart)
add_test(test_dboujnane_test_game_nb_cols ./game_test_dboujnane test_game_nb_cols)
add_test(test_dboujnane_test_game_is_wrapping ./game_test_dboujnane test_game_is_wrapping)
add_test(test_dboujnane_test_game_is_unique ./game_test_dboujnane test_game_is_unique)
add_test(test_dboujnane_testv2_is_over_unique ./game_test_dboujnane testv2_is_over_unique)
add_test(test_dboujnane_testv2_is_over_wrapping ./game_test_dboujnane testv2_is_over_wrapping)
add_test(test_dboujnane_testv2_game_restart_historique ./game_test_dboujnane testv2_game_restart_historique)
add_test(test_dboujnane_test_game_load_default ./game_test_dboujnane test_game_load_default)
add_test(test_dboujnane_test_game_load_solution ./game_test_dboujnane test_game_load_solution)


add_test(test_rmohammadi_dummy ./game_test_rmohammadi dummy)
add_test(test_rmohammadi_game_new ./game_test_rmohammadi game_new)
add_test(test_rmohammadi_game_new_empty ./game_test_rmohammadi game_new_empty)
add_test(test_rmohammadi_game_copy ./game_test_rmohammadi game_copy)
add_test(test_rmohammadi_game_equal ./game_test_rmohammadi game_equal)
add_test(test_rmohammadi_game_delete ./game_test_rmohammadi game_delete)
add_test(test_rmohammadi_set_square ./game_test_rmohammadi set_square)
add_test(test_rmohammadi_get_square ./game_test_rmohammadi get_square)
add_test(test_rmohammadi_game_new_empty_ext ./game_test_rmohammadi game_new_empty_ext)
add_test(test_rmohammadi_game_new_ext ./game_test_rmohammadi game_new_ext)
add_test(test_rmohammadi_game_nb_rows ./game_test_rmohammadi game_nb_rows)





add_test(test_dlubet_dummy ./game_test_dlubet dummy)
add_test(test_dlubet_test_game_is_empty ./game_test_dlubet game_is_empty)
add_test(test_dlubet_test_game_is_immutable ./game_test_dlubet game_is_immutable)
add_test(test_dlubet_test_game_has_error ./game_test_dlubet game_has_error)
add_test(test_dlubet_test_game_check_move ./game_test_dlubet game_check_move)
add_test(test_dlubet_test_game_get_number ./game_test_dlubet game_get_number)
add_test(test_dlubet_test_game_get_next_number ./game_test_dlubet game_get_next_number)
add_test(test_dlubet_test_game_get_next_square ./game_test_dlubet game_get_next_square)
add_test(test_dlubet_testv2_game_redo ./game_test_dlubet game_redo)
add_test(test_dlubet_testv2_game_undo ./game_test_dlubet game_undo)
add_test(test_dlubet_testv2_game_has_error_wrapping ./game_test_dlubet game_has_error_wrapping)
add_test(test_dlubet_testv2_game_has_error_unique ./game_test_dlubet game_has_error_unique)
add_test(test_dlubet_testv2_game_get_next_square_wrapping ./game_test_dlubet game_get_next_square_wrapping)
add_test(test_dlubet_testv2_game_get_next_number_wrapping ./game_test_dlubet game_get_next_number_wrapping)
add_test(test_dlubet_test_game_save ./game_test_dlubet game_save)
add_test(test_dlubet_test_game_solve ./game_test_dlubet game_solve)
add_test(test_dlubet_test_game_nb_solutions ./game_test_dlubet game_nb_solutions)


## copy useful data files in build dir
foreach(file "2.png" "4.png" "3.png"  "1.png" "arial.ttf")
  file(COPY ${file} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endforeach(file)
