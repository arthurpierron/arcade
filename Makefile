##
## EPITECH PROJECT, 2025
## G-OOP-400-LIL-4-1-arcade-14
## File description:
## Makefile
##

CXX         = g++
CXXFLAGS    = -Wall -Wextra -Werror -std=c++20 -I./include -fPIC
LDFLAGS     = -ldl
SFML_FLAGS  = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

NAME        = arcade
LIB_DIR     = ./lib

all: core graphicals games

core:
	$(CXX) $(CXXFLAGS) src/main.cpp src/core/Core.cpp -o $(NAME) $(LDFLAGS)

games: arcade_pacman.so

arcade_pacman.so:
	$(CXX) $(CXXFLAGS) -shared src/games/pacman/pacman.cpp src/games/pacman/PacmanPreview.cpp -o $(LIB_DIR)/arcade_pacman.so

graphicals: arcade_ncurses.so arcade_sdl2.so arcade_allegro5.so

arcade_ncurses.so:
	$(CXX) $(CXXFLAGS) -shared src/graphicals/Ncurses/NCursesDisplay.cpp -o $(LIB_DIR)/arcade_ncurses.so -lncurses

arcade_sdl2.so:
	$(CXX) $(CXXFLAGS) -shared src/graphicals/SDL2/SDL2Display.cpp -o $(LIB_DIR)/arcade_sdl2.so -lSDL2 -lSDL2_ttf -lSDL2_mixer -lSDL2_image

arcade_allegro5.so:
	$(CXX) $(CXXFLAGS) -shared src/graphicals/Allegro5/Allegro5Display.cpp -o $(LIB_DIR)/arcade_allegro5.so -lallegro_image -lallegro_font -lallegro_ttf -lallegro_audio -lallegro_acodec -lallegro_primitives -lallegro_memfile -lallegro

clean:
	rm -f src/*.o src/core/*.o src/graphicals/Ncurses/*.o

fclean: clean
	rm -f $(NAME)
	rm -f $(LIB_DIR)/*.so

re: fclean all

.PHONY: all core games graphicals clean fclean re