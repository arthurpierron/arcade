cmake_minimum_required(VERSION 3.20)
project(arcade CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
add_compile_options(-Wall -Wextra -Werror -Wpedantic)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)

include_directories(include)

add_executable(arcade src/main.cpp src/core/Core.cpp)
target_link_libraries(arcade ${CMAKE_DL_LIBS})

set(PACMAN_ASSETS
    "assets/pacman/open.png"
    "assets/pacman/close.png"
    "assets/pacman/wall.png"
    "assets/pacman/pacgum.png"
    "assets/pacman/super_pacgum.png"
    "assets/pacman/ghostdoor.png"
    "assets/pacman/ghost.png"
    "assets/pacman/ghost_blue.png"
    "assets/pacman/ghost_eyes.png"
    "assets/pacman/preview_pacman.png"
    "assets/pacman/map.txt"
)

set(PACMAN_GEN_SRCS "")

foreach(ASSET IN LISTS PACMAN_ASSETS)
    get_filename_component(FILENAME ${ASSET} NAME)
    string(REGEX REPLACE "[^a-zA-Z0-9]" "_" SYM_NAME "${FILENAME}")
    string(TOUPPER "${SYM_NAME}" SYM_NAME)

    set(GEN_FILE "${CMAKE_CURRENT_BINARY_DIR}/${FILENAME}.gen.cpp")

    execute_process(
        COMMAND xxd -i ${ASSET}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE XXD_OUT
    )

    string(REGEX REPLACE "unsigned char [a-zA-Z0-9_]+\\[\\]" "extern const unsigned char ${SYM_NAME}_DATA[]" XXD_OUT "${XXD_OUT}")
    string(REGEX REPLACE "unsigned int [a-zA-Z0-9_]+_len" "extern const unsigned int ${SYM_NAME}_SIZE" XXD_OUT "${XXD_OUT}")

    file(WRITE ${GEN_FILE} "namespace Arcade {\n${XXD_OUT}\n}\n")
    list(APPEND PACMAN_GEN_SRCS ${GEN_FILE})
endforeach()

add_library(arcade_pacman SHARED src/games/pacman/pacman.cpp ${PACMAN_GEN_SRCS})
set_target_properties(arcade_pacman PROPERTIES PREFIX "")


add_library(arcade_ncurses SHARED src/graphicals/Ncurses/NCursesDisplay.cpp)
set_target_properties(arcade_ncurses PROPERTIES PREFIX "")
target_link_libraries(arcade_ncurses ncurses)

add_library(arcade_sdl2 SHARED src/graphicals/SDL2/SDL2Display.cpp)
set_target_properties(arcade_sdl2 PROPERTIES PREFIX "")
target_link_libraries(arcade_sdl2 SDL2 SDL2_ttf SDL2_mixer SDL2_image)

add_library(arcade_allegro5 SHARED src/graphicals/Allegro5/Allegro5Display.cpp)
set_target_properties(arcade_allegro5 PROPERTIES PREFIX "")

set_target_properties(arcade_allegro5 PROPERTIES INSTALL_RPATH "$ORIGIN")
set_target_properties(arcade_allegro5 PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(arcade_allegro5 allegro allegro_image allegro_font allegro_ttf allegro_audio allegro_acodec allegro_primitives allegro_memfile)

set(SNAKE_ASSETS
    "assets/snake/apple.png"
    "assets/snake/head.png"
    "assets/snake/body.png"
    "assets/snake/preview_snake.png"
    "assets/snake/wall.png"
    "assets/snake/ground.png"
)

set(SNAKE_GEN_SRCS "")

foreach(ASSET IN LISTS SNAKE_ASSETS)
    get_filename_component(FILENAME ${ASSET} NAME)
    string(REGEX REPLACE "[^a-zA-Z0-9]" "_" SYM_NAME "${FILENAME}")
    string(TOUPPER "${SYM_NAME}" SYM_NAME)

    set(GEN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/${ASSET}.gen.cpp")

    execute_process(
        COMMAND xxd -i ${ASSET}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE XXD_OUT
    )

    string(REGEX REPLACE "unsigned char [a-zA-Z0-9_]+\\[\\]" "extern const unsigned char ${SYM_NAME}_DATA[]" XXD_OUT "${XXD_OUT}")
    string(REGEX REPLACE "unsigned int [a-zA-Z0-9_]+_len" "extern const unsigned int ${SYM_NAME}_SIZE" XXD_OUT "${XXD_OUT}")

    file(WRITE ${GEN_FILE} "namespace Arcade {\n${XXD_OUT}\n}\n")
    list(APPEND SNAKE_GEN_SRCS ${GEN_FILE})
endforeach()

add_library(arcade_snake SHARED src/games/snake/snake.cpp ${SNAKE_GEN_SRCS})
set_target_properties(arcade_snake PROPERTIES PREFIX "")