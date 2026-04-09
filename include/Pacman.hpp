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
#include <cmath>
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

    enum class Direction { UP, DOWN, LEFT, RIGHT, NONE };

    enum class GhostState {
        NORMAL,
        VULNERABLE,
        DEAD,
        RESPAWNING
    };

    class Ghost {
        public:
            Ghost(int id = -1, int x = 0, int y = 0);
            ~Ghost() = default;

            void updateRespawn(float deltaTime);
            void move(const std::vector<std::vector<TileType>>& map, int pacmanX, int pacmanY, const std::vector<Ghost>& allGhosts);
            void reverseDirection();

            int getId() const { return _id; }
            int getX() const { return _x; }
            int getY() const { return _y; }
            Direction getDir() const { return _dir; }
            GhostState getState() const { return _state; }

            void setDir(Direction dir) { _dir = dir; }
            void setState(GhostState state) { _state = state; }

        private:
            int _id;
            int _x;
            int _y;
            Direction _dir;
            GhostState _state;
            float _respawnTimer;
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
            void updateGhosts(float deltaTime);

            std::vector<std::vector<TileType>> _map;
            int _startX;
            int _startY;
            int _score;
            bool _isGameOver;
            bool _hasWon;
            int _pacgumsLeft;

            std::vector<unsigned char> _pacmanOpenImg;
            std::vector<unsigned char> _pacmanClosedImg;
            std::vector<unsigned char> _wallImg;
            std::vector<unsigned char> _pacgumImg;
            std::vector<unsigned char> _superPacgumImg;
            std::vector<unsigned char> _ghostDoor;
            std::vector<unsigned char> loadFile(const std::string& path);

            // ANIMATION CHRONOMETERS
            float _animTimer = 0.0f;
            float _animSpeed = 0.10f;
            bool _isMouthOpen = true;

            Direction _currentDir = Direction::NONE;
            Direction _nextDir = Direction::NONE;
            float _moveTimer = 0.0f;
            float _moveSpeed = 0.15f;

            std::vector<Ghost> _ghosts;
            std::vector<unsigned char> _ghostImg;
            std::vector<unsigned char> _ghostVulnerableImg;
            std::vector<unsigned char> _ghostDeadImg;

            float _ghostMoveTimer = 0.0f;
            float _ghostMoveSpeed = 0.40f;
            float _ghostReleaseTimer = 0.0f;
            float _ghostReleaseDelay = 10.0f;
            
            bool _isSuperModeActive = false;
            float _superModeTimer = 0.0f;
            float _superModeDuration = 8.0f;

            int _prevX = 0;
            int _prevY = 0;
    };

}