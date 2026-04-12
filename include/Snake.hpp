/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Snake.hpp
*/

#pragma once
#include "IGameModule.hpp"
#include <deque>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

namespace Arcade {

    enum class Direction { UP, DOWN, LEFT, RIGHT, NONE };

    struct Position {
        int x;
        int y;
        bool operator==(const Position& other) const {
            return x == other.x && y == other.y;
        }
    };

    class Snake : public IGameModule {
        public:
            Snake();
            ~Snake() override = default;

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
            void spawnApple();

            int _gridWidth;
            int _gridHeight;
            int _score;
            bool _isGameOver;
            bool _hasWon;
            std::vector<unsigned char> _appleImg;
            std::vector<unsigned char> _headImg;
            std::vector<unsigned char> _bodyImg;
            std::vector<unsigned char> _wallImg;
            std::vector<unsigned char> _groundImg;

            std::deque<Position> _body;
            Position _apple;

            Direction _currentDir;
            Direction _nextDir;
            
            float _moveTimer;
            float _moveSpeed;
    };
}