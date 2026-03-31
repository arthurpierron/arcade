/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** main.cpp
*/

#include "Core.hpp"
#include <iostream>

int main(int ac, char **av)
{
    if (ac != 2) {
        std::cerr << "Usage: ./arcade ./lib/arcade_xxx.so" << std::endl;
        return 84;
    }
    try {
        Arcade::Core arcadeCore(av[1]);
        arcadeCore.run(); 
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}