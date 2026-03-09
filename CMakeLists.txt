cmake_minimum_required(VERSION 3.3)
project(jeu C)
set(CMAKE_C_FLAGS "-std=c99 -Wall -g")

include(CTest)
enable_testing()

## find SDL2
include(sdl2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

## compilation rules
include_directories(${SDL2_ALL_INC})
add_executable(game_sdl main.c model.c)
target_link_libraries(game_sdl ${SDL2_ALL_LIBS} m game)

## copy useful ressources in the build directory
file(COPY res DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# Bibliothèques
add_library(game game.c game_aux.c game_ext.c queue.c game_tools.c game_private.c)
add_library(queue queue.c)

# Exécutables
add_executable(game_text game_text.c)
add_executable(game_test_cyguillot game_test_cyguillot.c)
add_executable(game_test_saaboaljaloo game_test_saaboaljaloo.c)
add_executable(game_test_claumay game_test_claumay.c)
add_executable(game_random game_random.c)
add_executable(game_solve game_solve.c)



# Lier les bibliothèques aux exécutables
target_link_libraries(game_text game)
target_link_libraries(game_test_claumay game)
target_link_libraries(game_test_saaboaljaloo game)
target_link_libraries(game_test_cyguillot game)
target_link_libraries(game_random game)
target_link_libraries(game_solve game)

# Tests cyguillot
add_test(test_cyguillot_dummy ./game_test_cyguillot dummy)
add_test(test_cyguillot_is_connected ./game_test_cyguillot game_is_connected)
add_test(test_cyguillot_get_piece_shape ./game_test_cyguillot game_get_piece_shape)
add_test(test_cyguillot_game_get_piece_orientation ./game_test_cyguillot game_get_piece_orientation)
add_test(test_cyguillot_reset_orientation ./game_test_cyguillot game_reset_orientation)
add_test(test_cyguillot_shuffle_orientation ./game_test_cyguillot game_shuffle_orientation)
add_test(test_cyguillot_game_play_move ./game_test_cyguillot game_play_move)
add_test(test_cyguillot_game_won ./game_test_cyguillot game_won)
add_test(test_cyguillot_game_nb_rows ./game_test_cyguillot game_nb_rows)
add_test(test_cyguillot_game_nb_cols ./game_test_cyguillot game_nb_cols)

# Tests saaboaljaloo
add_test(test_saaboaljaloo_dummy ./game_test_saaboaljaloo dummy)
add_test(test_saaboaljaloo_game_delete ./game_test_saaboaljaloo game_delete)
add_test(test_saaboaljaloo_game_new_empty ./game_test_saaboaljaloo game_new_empty)
add_test(test_saaboaljaloo_game_is_well_paired ./game_test_saaboaljaloo game_is_well_paired)
add_test(test_saaboaljaloo_game_equal ./game_test_saaboaljaloo game_equal)
add_test(test_saaboaljaloo_game_default ./game_test_saaboaljaloo game_default)
add_test(test_saaboaljaloo_game_get_ajacent_square ./game_test_saaboaljaloo game_get_ajacent_square)
add_test(test_saaboaljaloo_game_has_half_edge ./game_test_saaboaljaloo game_has_half_edge)
add_test(test_saaboaljaloo_game_new_empty_ext ./game_test_saaboaljaloo game_new_empty_ext)
add_test(test_saaboaljaloo_game_is_wrapping ./game_test_saaboaljaloo game_is_wrapping)

# Tests claumay
add_test(test_claumay_dummy ./game_test_claumay dummy)
add_test(test_claumay_game_new ./game_test_claumay game_new)
add_test(test_claumay_game_print ./game_test_claumay game_print)
add_test(test_claumay_game_copy ./game_test_claumay game_copy)
add_test(test_claumay_game_set_piece_orientation ./game_test_claumay game_set_piece_orientation)
add_test(test_claumay_game_set_piece_shape ./game_test_claumay game_set_piece_shape)
add_test(test_claumay_game_default_solution ./game_test_claumay game_default_solution)
add_test(test_claumay_game_check_edge ./game_test_claumay game_check_edge)
add_test(test_claumay_game_new_ext ./game_test_claumay game_new_ext)
add_test(test_claumay_game_undo ./game_test_claumay game_undo)
add_test(test_claumay_game_redo ./game_test_claumay game_redo)