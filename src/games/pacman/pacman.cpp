/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** pacman.cpp
*/

#include "Pacman.hpp"
#include "IDisplayModule.hpp"
#include <iostream>
#include <unordered_map>
#include <sstream>

extern unsigned char assets_pacman_preview_pacman_png[];
extern unsigned int assets_pacman_preview_pacman_png_len;

namespace Arcade {

    extern const unsigned char OPEN_PNG_DATA[];
    extern const unsigned int  OPEN_PNG_SIZE;
    extern const unsigned char CLOSE_PNG_DATA[];
    extern const unsigned int  CLOSE_PNG_SIZE;
    extern const unsigned char WALL_PNG_DATA[];
    extern const unsigned int  WALL_PNG_SIZE;
    extern const unsigned char PACGUM_PNG_DATA[];
    extern const unsigned int  PACGUM_PNG_SIZE;
    extern const unsigned char SUPER_PACGUM_PNG_DATA[];
    extern const unsigned int  SUPER_PACGUM_PNG_SIZE;
    extern const unsigned char GHOSTDOOR_PNG_DATA[];
    extern const unsigned int  GHOSTDOOR_PNG_SIZE;
    extern const unsigned char GHOST_PNG_DATA[];
    extern const unsigned int  GHOST_PNG_SIZE;
    extern const unsigned char GHOST_BLUE_PNG_DATA[];
    extern const unsigned int  GHOST_BLUE_PNG_SIZE;
    extern const unsigned char GHOST_EYES_PNG_DATA[];
    extern const unsigned int  GHOST_EYES_PNG_SIZE;
    extern const unsigned char PREVIEW_PACMAN_PNG_DATA[];
    extern const unsigned int  PREVIEW_PACMAN_PNG_SIZE;
    extern const unsigned char MAP_TXT_DATA[];
    extern const unsigned int  MAP_TXT_SIZE;

    Ghost::Ghost(int id, int x, int y) : 
        _id(id), _x(x), _y(y), _dir(Direction::UP), _state(GhostState::NORMAL), _respawnTimer(0.0f) {}

    void Ghost::updateRespawn(float deltaTime) {
        if (_state == GhostState::RESPAWNING) {
            _respawnTimer += deltaTime;
            if (_respawnTimer >= 5.0f) {
                _state = GhostState::NORMAL;
                _respawnTimer = 0.0f;
            }
        }
    }

    void Ghost::reverseDirection() {
        if (_dir == Direction::UP) _dir = Direction::DOWN;
        else if (_dir == Direction::DOWN) _dir = Direction::UP;
        else if (_dir == Direction::LEFT) _dir = Direction::RIGHT;
        else if (_dir == Direction::RIGHT) _dir = Direction::LEFT;
    }

    void Ghost::move(const std::vector<std::vector<TileType>>& map, int pacmanX, int pacmanY, const std::vector<Ghost>& allGhosts) {
        if (_state == GhostState::RESPAWNING) return;

        int gridWidth = map[0].size();
        int gridHeight = map.size();
        std::vector<Direction> possibleDirs;

        auto checkAndAddDir = [&](Direction dir, Direction oppositeDir, int dx, int dy) {
            if (_dir == oppositeDir) return;
            int testX = _x + dx;
            int testY = _y + dy;
            if (testX < 0) testX = gridWidth - 1;
            if (testX >= gridWidth) testX = 0;

            bool isOccupied = false;
            if (_state != GhostState::DEAD && _state != GhostState::RESPAWNING) {
                for (const auto& otherGhost : allGhosts) {
                    if (otherGhost.getId() != _id && otherGhost.getX() == testX && otherGhost.getY() == testY && 
                        otherGhost.getState() != GhostState::DEAD && otherGhost.getState() != GhostState::RESPAWNING) {
                        isOccupied = true;
                        break;
                    }
                }
            }

            bool isWall = (map[testY][testX] == TileType::WALL);
            if (_state == GhostState::DEAD) isWall = false;

            if (testY >= 0 && testY < gridHeight && !isWall && !isOccupied) {
                possibleDirs.push_back(dir);
            }
        };

        checkAndAddDir(Direction::UP, Direction::DOWN, 0, -1);
        checkAndAddDir(Direction::DOWN, Direction::UP, 0, 1);
        checkAndAddDir(Direction::LEFT, Direction::RIGHT, -1, 0);
        checkAndAddDir(Direction::RIGHT, Direction::LEFT, 1, 0);

        if (possibleDirs.empty()) {
            reverseDirection();
            possibleDirs.push_back(_dir);
        }

        int targetX = pacmanX;
        int targetY = pacmanY;

        if (_state == GhostState::DEAD) {
            bool found = false;
            for (int y = 0; y < gridHeight && !found; ++y) {
                for (int x = 0; x < gridWidth && !found; ++x) {
                    if (map[y][x] == TileType::GHOST_ZONE) {
                        targetX = x; targetY = y; found = true;
                    }
                }
            }
        } 
        else if (map[_y][_x] == TileType::GHOST_ZONE) {
            targetX = _x; targetY = _y - 4;
        } 
        else if (_state == GhostState::NORMAL) {
            if (_id == 0) { targetX = pacmanX; targetY = pacmanY; }
            else if (_id == 1) { targetX = pacmanX; targetY = pacmanY - 3; }
            else if (_id == 2) { targetX = pacmanX + 3; targetY = pacmanY; }
            else if (_id == 3) { targetX = pacmanX; targetY = pacmanY + 3; }
        }

        Direction bestDir = possibleDirs[0];
        int minDistance = 999999;

        for (Direction dir : possibleDirs) {
            int nextX = _x; int nextY = _y;
            if (dir == Direction::UP) nextY--;
            else if (dir == Direction::DOWN) nextY++;
            else if (dir == Direction::LEFT) nextX--;
            else if (dir == Direction::RIGHT) nextX++;

            int distance = std::abs(nextX - targetX) + std::abs(nextY - targetY);
            if (_state == GhostState::VULNERABLE) distance = -distance; 

            if (distance < minDistance) {
                minDistance = distance;
                bestDir = dir;
            }
        }

        _dir = bestDir;
        if (_dir == Direction::UP) _y--;
        else if (_dir == Direction::DOWN) _y++;
        else if (_dir == Direction::LEFT) _x--;
        else if (_dir == Direction::RIGHT) _x++;

        if (_x < 0) _x = gridWidth - 1;
        else if (_x >= gridWidth) _x = 0;
        
        if (_state == GhostState::DEAD && map[_y][_x] == TileType::GHOST_ZONE) {
            _state = GhostState::RESPAWNING;
            _respawnTimer = 0.0f;
        }
    }

    Pacman::Pacman() {
        _startX = 0;
        _startY = 0;
        _score = 0;
        _isGameOver = false;
        _hasWon = false;
        _currentDir = Direction::NONE;
        _nextDir = Direction::NONE;
        _moveTimer = 0;
        _animSpeed = 0;
        _animTimer = 0;
        _isMouthOpen = true;
        _pacgumsLeft = 0;
        _moveSpeed = 0;
        _ghostMoveTimer = 0.0f;
        _ghostMoveSpeed = 0.0f;
        _ghostReleaseDelay = 10.0f;
        _ghostReleaseTimer = 0.0f;
        _superModeDuration = 8.0f;
        _superModeTimer = 0.0f;
    }

    void Pacman::init() {
        _score = 0;
        _isGameOver = false;
        _hasWon = false;
        _currentDir = Direction::NONE;
        _nextDir = Direction::NONE;
        _moveTimer = 0;
        _animSpeed = 0.10f;
        _animTimer = 0;
        _pacgumsLeft = 0;
        _moveSpeed = 0.15f;
        _ghostMoveTimer = 0.0f;
        _ghostMoveSpeed = 0.40f;
        _ghostReleaseDelay = 10.0f;
        _ghostReleaseTimer = 0.0f;
        _superModeDuration = 8.0f;
        _superModeTimer = 0.0f;
        _isMouthOpen = true;
        _pacmanOpenImg.assign(OPEN_PNG_DATA, OPEN_PNG_DATA + OPEN_PNG_SIZE);
        _pacmanClosedImg.assign(CLOSE_PNG_DATA, CLOSE_PNG_DATA + CLOSE_PNG_SIZE);
        _wallImg.assign(WALL_PNG_DATA, WALL_PNG_DATA + WALL_PNG_SIZE);
        _pacgumImg.assign(PACGUM_PNG_DATA, PACGUM_PNG_DATA + PACGUM_PNG_SIZE);
        _superPacgumImg.assign(SUPER_PACGUM_PNG_DATA, SUPER_PACGUM_PNG_DATA + SUPER_PACGUM_PNG_SIZE);
        _ghostDoor.assign(GHOSTDOOR_PNG_DATA, GHOSTDOOR_PNG_DATA + GHOSTDOOR_PNG_SIZE);
        _ghostImg.assign(GHOST_PNG_DATA, GHOST_PNG_DATA + GHOST_PNG_SIZE);
        _ghostVulnerableImg.assign(GHOST_BLUE_PNG_DATA, GHOST_BLUE_PNG_DATA + GHOST_BLUE_PNG_SIZE);
        _ghostDeadImg.assign(GHOST_EYES_PNG_DATA, GHOST_EYES_PNG_DATA + GHOST_EYES_PNG_SIZE);
        
        loadMap();
    }

    void Pacman::loadMap() {
        _map.clear();
        _ghosts.clear();
        _pacgumsLeft = 0;
        int ghostId = 0;

        std::string mapContent(reinterpret_cast<const char*>(MAP_TXT_DATA), MAP_TXT_SIZE);
        std::istringstream file(mapContent);
        static const std::unordered_map<char, TileType> tileDictionary = {
            {'#', TileType::WALL},
            {'.', TileType::PACGUM},
            {'O', TileType::SUPER_PACGUM},
            {'-', TileType::GHOST_DOOR},
            {'G', TileType::GHOST_ZONE}
        };

        std::string line;
        int y = 0;
        
        while (std::getline(file, line)) {
            std::vector<TileType> row;
            
            for (int x = 0; x < (int)line.size(); ++x) {
                char c = line[x];
                if (c == 'P') {
                    row.push_back(TileType::EMPTY);
                    _startX = x;
                    _startY = y;
                } else if (c == 'G') {
                    row.push_back(TileType::GHOST_ZONE);
                    _ghosts.push_back(Ghost(ghostId, x, y));
                    ghostId++;
                } else if (tileDictionary.find(c) != tileDictionary.end()) {
                    row.push_back(tileDictionary.at(c));
                    if (tileDictionary.at(c) == TileType::PACGUM || tileDictionary.at(c) == TileType::SUPER_PACGUM) {
                        _pacgumsLeft++;
                    }
                } 
                else {
                    row.push_back(TileType::EMPTY);
                }
            }
            _map.push_back(row);
            y++;
        }
    }

    void Pacman::update(float deltaTime, const std::vector<Key>& keys) {
        if (_isGameOver || _hasWon) return;

        for (auto key : keys) {
            if (key == Key::UP) _nextDir = Direction::UP;
            else if (key == Key::DOWN) _nextDir = Direction::DOWN;
            else if (key == Key::LEFT) _nextDir = Direction::LEFT;
            else if (key == Key::RIGHT) _nextDir = Direction::RIGHT;
        }
        _moveTimer += deltaTime;
        _animTimer += deltaTime;
        if (_animTimer >= _animSpeed) {
            _animTimer = 0.0f;
            _isMouthOpen = !_isMouthOpen;
        }

        if (_moveTimer >= _moveSpeed) {
            _moveTimer = 0.0f;

            int gridWidth = _map[0].size();
            int gridHeight = _map.size();

            auto getTargetPos = [&](Direction dir, int& x, int& y) {
                x = _startX; y = _startY;
                if (dir == Direction::UP) y--;
                else if (dir == Direction::DOWN) y++;
                else if (dir == Direction::LEFT) x--;
                else if (dir == Direction::RIGHT) x++;

                if (x < 0) x = gridWidth - 1;
                else if (x >= gridWidth) x = 0;
            };

            auto isWall = [&](int x, int y) {
                if (y < 0 || y >= gridHeight || x < 0 || x >= gridWidth) return true;
                TileType type = _map[y][x];
                return (type == TileType::WALL || type == TileType::GHOST_DOOR);
            };
    
            int testX, testY = 0;
            getTargetPos(_nextDir, testX, testY);

            if (!isWall(testX, testY)) {
                _currentDir = _nextDir;
                _prevX = _startX;
                _prevY = _startY;
                _startX = testX;
                _startY = testY;
            } 
            else {
                getTargetPos(_currentDir, testX, testY);
                if (!isWall(testX, testY)) {
                    _prevX = _startX;
                    _prevY = _startY;
                    _startX = testX;
                    _startY = testY;
                }
            }


            TileType currentTile = _map[_startY][_startX];
            if (currentTile == TileType::PACGUM || currentTile == TileType::SUPER_PACGUM) {
               if (currentTile == TileType::PACGUM) {
                    _score += 10;
                } else if (currentTile == TileType::SUPER_PACGUM) {
                    _score += 50;
                    _isSuperModeActive = true;
                    _superModeTimer = 0.0f;
                    for (auto& ghost : _ghosts) {
                        if (ghost.getState() != GhostState::DEAD) {
                            ghost.setState(GhostState::VULNERABLE);
                            ghost.reverseDirection();
                        }
                    }
                }

                _map[_startY][_startX] = TileType::EMPTY;
                _pacgumsLeft--;

                if (_pacgumsLeft <= 0) {
                    if (_moveSpeed > 0.05f) {
                        _moveSpeed -= 0.02f; 
                    }
                    loadMap();
                    _currentDir = Direction::NONE;
                    _nextDir = Direction::NONE;
                    _moveTimer = 0.0f;
                }
            }
        }
        if (_isSuperModeActive) {
            _superModeTimer += deltaTime;
            if (_superModeTimer >= _superModeDuration) {
                _isSuperModeActive = false;
                for (auto& ghost : _ghosts) {
                    if (ghost.getState() == GhostState::VULNERABLE) {
                        ghost.setState(GhostState::NORMAL);
                    }
                }
            }
        }
        updateGhosts(deltaTime);
        for (auto& ghost : _ghosts) {
            if (ghost.getState() == GhostState::DEAD)
                continue;
            if (ghost.getX() == _startX && ghost.getY() == _startY) {
                if (ghost.getState() == GhostState::NORMAL) {
                    _isGameOver = true;
                } else if (ghost.getState() == GhostState::VULNERABLE) {
                    ghost.setState(GhostState::DEAD);
                    _score += 200;
                }
            }
        }
    }

    void Pacman::render(IDisplayModule& display) {
        if (_map.empty() || _map[0].empty()) return; 

        int gridHeight = _map.size();
        int gridWidth = _map[0].size();
        std::vector<Cell> gridCells;
        Ghost currentGhost;

        for (int y = 0; y < gridHeight; ++y) {
            for (int x = 0; x < gridWidth; ++x) {
                Cell cell; 
                cell.imageData = nullptr;
                cell.imageSize = 0;

                bool isGhostHere = false;
                for (const auto& ghost : _ghosts) {
                    if (ghost.getX() == x && ghost.getY() == y) {
                        isGhostHere = true;
                        currentGhost = ghost;
                        break;
                    }
                }
                if (x == _startX && y == _startY) {
                    cell.c = 'C';
                    cell.fg = Colors::Yellow;
                    cell.bg = Colors::Black;
                    if (!_pacmanOpenImg.empty() && !_pacmanClosedImg.empty()) {
                        cell.imageData = _isMouthOpen ? _pacmanOpenImg.data() : _pacmanClosedImg.data();
                        cell.imageSize = _isMouthOpen ? _pacmanOpenImg.size() : _pacmanClosedImg.size();
                    }
                    if (cell.imageData != nullptr) {
                        switch (_currentDir) {
                            case Direction::RIGHT:
                                cell.imageAngle = 0.0f;
                                cell.imageFlipX = false;
                                break;
                            case Direction::DOWN:
                                cell.imageAngle = 90.0f;
                                cell.imageFlipX = false;
                                break;
                            case Direction::UP:
                                cell.imageAngle = 270.0f;
                                cell.imageFlipX = false;
                                break;
                            case Direction::LEFT:
                                cell.imageAngle = 0.0f;
                                cell.imageFlipX = true;
                                break;
                            case Direction::NONE:
                            default:
                                break;
                        }
                    }
                } else if (isGhostHere) {
                    cell.c = 'G'; 
                    cell.fg = Colors::Red;
                    cell.bg = Colors::Black;
   
                    if (currentGhost.getState() == GhostState::NORMAL && !_ghostImg.empty()) {
                        cell.imageData = _ghostImg.data();
                        cell.imageSize = _ghostImg.size();
                    } else if (currentGhost.getState() == GhostState::VULNERABLE && !_ghostVulnerableImg.empty()) {
                        cell.imageData = _ghostVulnerableImg.data();
                        cell.imageSize = _ghostVulnerableImg.size();
                        cell.fg = Colors::LightBlue;
                    } else if ((currentGhost.getState() == GhostState::DEAD || currentGhost.getState() == GhostState::RESPAWNING) && !_ghostDeadImg.empty()) {
                        cell.imageData = _ghostDeadImg.data();
                        cell.imageSize = _ghostDeadImg.size();
                        cell.c = '"';
                        cell.fg = Colors::White;
                    }
                } else {
                    switch (_map[y][x]) {
                        case TileType::WALL:
                            cell.c = '#';
                            cell.fg = Colors::Blue;
                            cell.bg = Colors::Blue;
                            if (!_wallImg.empty()) {
                                cell.imageData = _wallImg.data();
                                cell.imageSize = _wallImg.size();
                            }
                            break;
                        case TileType::PACGUM:
                            cell.c = '.';
                            cell.fg = Colors::Yellow;
                            cell.bg = Colors::Black;
                            if (!_pacgumImg.empty()) {
                                cell.imageData = _pacgumImg.data();
                                cell.imageSize = _pacgumImg.size();
                            }
                            break;
                        case TileType::SUPER_PACGUM:
                            cell.c = 'O';
                            cell.fg = Colors::White;
                            cell.bg = Colors::Black;
                            if (!_superPacgumImg.empty()) {
                                cell.imageData = _superPacgumImg.data();
                                cell.imageSize = _superPacgumImg.size();
                            }
                            break;
                        case TileType::GHOST_DOOR:
                            cell.c = '-';
                            cell.fg = Colors::Magenta;
                            cell.bg = Colors::Black;
                            if (!_ghostDoor.empty()) {
                                cell.imageData = _ghostDoor.data();
                                cell.imageSize = _ghostDoor.size();
                            }
                            break;
                        case TileType::GHOST_ZONE:
                        case TileType::EMPTY:
                        default:
                            cell.c = ' ';
                            cell.fg = Colors::Black;
                            cell.bg = Colors::Black;
                            break;
                    }
                }
                gridCells.push_back(cell);
            }
        }

        display.drawGrid(gridCells, gridWidth, gridHeight, 
                         0.1f, 0.1f, 0.9f, 0.9f, 
                         -1, -1, {});
        display.drawText("SCORE: " + std::to_string(_score), 0.5f, 0.05f, Colors::White);
    }

    void Pacman::updateGhosts(float deltaTime) {
        if (_ghostReleaseTimer < _ghostReleaseDelay) {
            _ghostReleaseTimer += deltaTime;
            return;
        }
        
        for (auto& ghost : _ghosts) {
            ghost.updateRespawn(deltaTime);
        }

        _ghostMoveTimer += deltaTime;
        if (_ghostMoveTimer < _ghostMoveSpeed) return; 
        _ghostMoveTimer = 0.0f;
        for (auto& ghost : _ghosts) {
            int prevGhostX = ghost.getX();
            int prevGhostY = ghost.getY(); 
            ghost.move(_map, _startX, _startY, _ghosts);

            bool isExactHit = (ghost.getX() == _startX && ghost.getY() == _startY);
            bool isSwapHit = (ghost.getX() == _prevX && ghost.getY() == _prevY && prevGhostX == _startX && prevGhostY == _startY);

            if (isExactHit || isSwapHit) {
                if (ghost.getState() == GhostState::NORMAL) {
                    _isGameOver = true;
                } else if (ghost.getState() == GhostState::VULNERABLE) {
                    ghost.setState(GhostState::DEAD);
                    _score += 200;
                    ghost.reverseDirection();
                }
            }
        }
    }

    void Pacman::close() {}
    bool Pacman::isGameOver() const { return _isGameOver; }
    bool Pacman::hasWon() const { return _hasWon; }
    int Pacman::getScore() const { return _score; }
    std::string Pacman::getName() const { return "Pacman"; }

    void Pacman::onMouseEvent(const MouseEvent& event) { (void)event; }
    const unsigned char* Pacman::getMusicData() const { return nullptr; }
    unsigned int Pacman::getMusicSize() const { return 0; }
}

extern "C" {
    Arcade::IGameModule* createGame() {
        return new Arcade::Pacman();
    }

    void destroyGame(Arcade::IGameModule* game) {
        delete game;
    }

    void getPreviewData(const unsigned char** data, unsigned int* size) {
        *data = Arcade::PREVIEW_PACMAN_PNG_DATA;
        *size = Arcade::PREVIEW_PACMAN_PNG_SIZE;
    }
}