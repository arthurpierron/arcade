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

all: core games graphicals

core:
	$(CXX) $(CXXFLAGS) src/main.cpp -o $(NAME) $(LDFLAGS)

games: arcade_snake.so

arcade_snake.so:
	$(CXX) $(CXXFLAGS) -shared src/Snake.cpp -o $(LIB_DIR)/arcade_snake.so

graphicals: arcade_sfml.so

arcade_sfml.so:
	$(CXX) $(CXXFLAGS) -shared src/SFMLDisplay.cpp -o $(LIB_DIR)/arcade_sfml.so $(SFML_FLAGS)

clean:
	rm -f src/*.o

fclean: clean
	rm -f $(NAME)
	rm -f $(LIB_DIR)/*.so

re: fclean all

.PHONY: all core games graphicals clean fclean re