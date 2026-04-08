/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Pacman.hpp
*/

#pragma once
#include <vector>
#include <string>
#include <fstream>
#include "IGameModule.hpp"

namespace Arcade {

    enum class TileType {
        WALL,
        EMPTY,
        PACGUM,
        SUPER_PACGUM,
        GHOST_DOOR,
        GHOST_ZONE
    };

    class Pacman : public IGameModule {
        public:
            Pacman();
            ~Pacman() override = default;

            void init() override;
            void close() override;
            void update(float deltaTime, const std::vector<Key>& keys) override;
            void render(IDisplayModule& display) override;
            bool isGameOver() const override;
            bool hasWon() const override;
            int getScore() const override;
            std::string getName() const override;
            void onMouseEvent(const MouseEvent& event) override;
            const unsigned char* getMusicData() const override;
            unsigned int getMusicSize() const override;

        private:
            void loadMap(); 

            std::vector<std::vector<TileType>> _map;
            int _startX;
            int _startY;
            int _score;
            bool _isGameOver;
            bool _hasWon;

            std::vector<unsigned char> _pacmanImg;
            std::vector<unsigned char> _wallImg;
            std::vector<unsigned char> _pacgumImg;
            std::vector<unsigned char> _superPacgumImg;
            std::vector<unsigned char> _ghostDoor;
            std::vector<unsigned char> loadFile(const std::string& path);

            enum class Direction { UP, DOWN, LEFT, RIGHT, NONE };
            Direction _currentDir = Direction::NONE;
            Direction _nextDir = Direction::NONE;
            float _moveTimer = 0.0f;
            float _moveSpeed = 0.15f;
    };

}