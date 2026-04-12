/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** snake.cpp
*/

#include "Snake.hpp"
#include "IDisplayModule.hpp"
#include <iostream>
#include <algorithm>

namespace Arcade {

    extern const unsigned char APPLE_PNG_DATA[];
    extern const unsigned int  APPLE_PNG_SIZE;
    extern const unsigned char HEAD_PNG_DATA[];
    extern const unsigned int  HEAD_PNG_SIZE;
    extern const unsigned char BODY_PNG_DATA[];
    extern const unsigned int  BODY_PNG_SIZE;
    extern const unsigned char PREVIEW_SNAKE_PNG_DATA[];
    extern const unsigned int  PREVIEW_SNAKE_PNG_SIZE;
    extern const unsigned char WALL_PNG_DATA[];
    extern const unsigned int  WALL_PNG_SIZE;
    extern const unsigned char GROUND_PNG_DATA[];
    extern const unsigned int  GROUND_PNG_SIZE;

    Snake::Snake() : _gridWidth(20), _gridHeight(20) {
        srand(time(nullptr));
    }

    void Snake::init() {
        _score = 0;
        _isGameOver = false;
        _hasWon = false;
        _currentDir = Direction::RIGHT;
        _nextDir = Direction::RIGHT;
        _moveTimer = 0.0f;
        _moveSpeed = 0.15f;

        _body.clear();
        _body.push_back({10, 10});
        _body.push_back({9, 10});
        _body.push_back({8, 10});
        _body.push_back({7, 10});

        _appleImg.assign(APPLE_PNG_DATA, APPLE_PNG_DATA + APPLE_PNG_SIZE);
        _headImg.assign(HEAD_PNG_DATA, HEAD_PNG_DATA + HEAD_PNG_SIZE);
        _bodyImg.assign(BODY_PNG_DATA, BODY_PNG_DATA + BODY_PNG_SIZE);
        _wallImg.assign(WALL_PNG_DATA, WALL_PNG_DATA + WALL_PNG_SIZE);
        _groundImg.assign(GROUND_PNG_DATA, GROUND_PNG_DATA + GROUND_PNG_SIZE);

        spawnApple();
    }

    void Snake::spawnApple() {
        bool validPos = false;
        while (!validPos) {
            _apple.x = 1 + rand() % (_gridWidth - 2);
            _apple.y = 1 + rand() % (_gridHeight - 2);
            
            validPos = true;
            for (const auto& part : _body) {
                if (part.x == _apple.x && part.y == _apple.y) {
                    validPos = false;
                    break;
                }
            }
        }
    }

    void Snake::update(float deltaTime, const std::vector<Key>& keys) {
        if (_isGameOver || _hasWon) return;

        for (auto key : keys) {
            if (key == Key::UP && _currentDir != Direction::DOWN) _nextDir = Direction::UP;
            else if (key == Key::DOWN && _currentDir != Direction::UP) _nextDir = Direction::DOWN;
            else if (key == Key::LEFT && _currentDir != Direction::RIGHT) _nextDir = Direction::LEFT;
            else if (key == Key::RIGHT && _currentDir != Direction::LEFT) _nextDir = Direction::RIGHT;
        }

        _moveTimer += deltaTime;
        if (_moveTimer >= _moveSpeed) {
            _moveTimer = 0.0f;
            _currentDir = _nextDir;

            Position newHead = _body.front();
            if (_currentDir == Direction::UP) newHead.y--;
            else if (_currentDir == Direction::DOWN) newHead.y++;
            else if (_currentDir == Direction::LEFT) newHead.x--;
            else if (_currentDir == Direction::RIGHT) newHead.x++;

            if (newHead.x <= 0 || newHead.x >= _gridWidth - 1 || 
                newHead.y <= 0 || newHead.y >= _gridHeight - 1) {
                _isGameOver = true;
                return;
            }

            for (const auto& part : _body) {
                if (part.x == newHead.x && part.y == newHead.y) {
                    _isGameOver = true;
                    return;
                }
            }

            _body.push_front(newHead);

            if (newHead.x == _apple.x && newHead.y == _apple.y) {
                _score += 100;
                if (_moveSpeed > 0.05f) _moveSpeed -= 0.005f; 
                if (_body.size() >= (size_t)((_gridWidth - 2) * (_gridHeight - 2))) {
                    _hasWon = true;
                    return;
                }
                spawnApple();
            } else {
                _body.pop_back();
            }
        }
    }

    void Snake::render(IDisplayModule& display) {
        std::vector<Cell> gridCells;

        for (int y = 0; y < _gridHeight; ++y) {
            for (int x = 0; x < _gridWidth; ++x) {
                Cell cell;
                cell.imageData = nullptr;
                cell.imageSize = 0;
                
                if (x == 0 || x == _gridWidth - 1 || y == 0 || y == _gridHeight - 1) {
                    cell.c = '#';
                    cell.fg = Colors::Blue;
                    cell.bg = Colors::Blue;
                    if (!_wallImg.empty()) {
                        cell.imageData = _wallImg.data();
                        cell.imageSize = _wallImg.size();
                    }
                }
                else if (x == _apple.x && y == _apple.y) {
                    cell.c = 'O';
                    cell.fg = Colors::Red;
                    cell.bg = Colors::Black;
                    if (!_appleImg.empty()) {
                        cell.imageData = _appleImg.data();
                        cell.imageSize = _appleImg.size();
                    }
                } else {
                    cell.c = ' ';
                    cell.fg = Colors::Black;
                    cell.bg = Colors::Black;
                    if (!_groundImg.empty()) {
                        cell.imageData = _groundImg.data();
                        cell.imageSize = _groundImg.size();
                    }
                }
                gridCells.push_back(cell);
            }
        }

        for (size_t i = 0; i < _body.size(); ++i) {
            int index = _body[i].y * _gridWidth + _body[i].x;
            if (i == 0) {
                gridCells[index].c = '@';
                gridCells[index].fg = Colors::Yellow;
                if (!_headImg.empty()) {
                    gridCells[index].imageData = _headImg.data();
                    gridCells[index].imageSize = _headImg.size();
                    
                    if (_currentDir == Direction::RIGHT) gridCells[index].imageAngle = 0.0f;
                    else if (_currentDir == Direction::DOWN) gridCells[index].imageAngle = 90.0f;
                    else if (_currentDir == Direction::LEFT) { gridCells[index].imageAngle = 0.0f; gridCells[index].imageFlipX = true; }
                    else if (_currentDir == Direction::UP) gridCells[index].imageAngle = 270.0f;
                }
            } else {
                gridCells[index].c = 'o';
                gridCells[index].fg = Colors::Green;
                if (!_bodyImg.empty()) {
                    gridCells[index].imageData = _bodyImg.data();
                    gridCells[index].imageSize = _bodyImg.size();
                }
            }
        }

        display.drawGrid(gridCells, _gridWidth, _gridHeight, 0.275f, 0.1f, 0.725f, 0.9f, -1, -1, {});
        display.drawText("SCORE: " + std::to_string(_score), 0.5f, 0.05f, Colors::White);
    }

    void Snake::close() {}
    bool Snake::isGameOver() const { return _isGameOver; }
    bool Snake::hasWon() const { return _hasWon; }
    int Snake::getScore() const { return _score; }
    std::string Snake::getName() const { return "Snake"; }
    void Snake::onMouseEvent(const MouseEvent& event) { (void)event; }
    const unsigned char* Snake::getMusicData() const { return nullptr; }
    unsigned int Snake::getMusicSize() const { return 0; }
}

extern "C" {
    Arcade::IGameModule* createGame() {
        return new Arcade::Snake();
    }
    
    void destroyGame(Arcade::IGameModule* game) {
        delete game;
    }

    void getPreviewData(const unsigned char** data, unsigned int* size) {
            *data = Arcade::PREVIEW_SNAKE_PNG_DATA;
            *size = Arcade::PREVIEW_SNAKE_PNG_SIZE;
    }
}