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

namespace Arcade {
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
        _pacmanOpenImg = loadFile("assets/pacman/open.png");
        _pacmanClosedImg = loadFile("assets/pacman/close.png");
        _wallImg = loadFile("assets/pacman/wall.png");
        _pacgumImg = loadFile("assets/pacman/pacgum.png");
        _superPacgumImg = loadFile("assets/pacman/super_pacgum.png");
        _ghostDoor = loadFile("assets/pacman/ghostdoor.png");
        _ghostImg = loadFile("assets/pacman/ghost.png");
        _ghostVulnerableImg = loadFile("assets/pacman/ghost_blue.png"); 
        _ghostDeadImg = loadFile("assets/pacman/ghost_eyes.png");
        loadMap();
    }

    void Pacman::loadMap() {
        _map.clear();
        _ghosts.clear();
        _pacgumsLeft = 0;
        int ghostId = 0;
        std::ifstream file("assets/pacman/map.txt");

        if (!file.is_open()) {
            std::cerr << "Erreur: Impossible d'ouvrir assets/map.txt" << std::endl;
            return;
        }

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
                    _ghosts.push_back({ghostId, x, y, Direction::UP, GhostState::NORMAL, 0.0f}); 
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
                        if (ghost.state != GhostState::DEAD) {
                            ghost.state = GhostState::VULNERABLE;
                            if (ghost.dir == Direction::UP) ghost.dir = Direction::DOWN;
                            else if (ghost.dir == Direction::DOWN) ghost.dir = Direction::UP;
                            else if (ghost.dir == Direction::LEFT) ghost.dir = Direction::RIGHT;
                            else if (ghost.dir == Direction::RIGHT) ghost.dir = Direction::LEFT;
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
                    if (ghost.state == GhostState::VULNERABLE) {
                        ghost.state = GhostState::NORMAL;
                    }
                }
            }
        }
        updateGhosts(deltaTime);
        for (auto& ghost : _ghosts) {
            if (ghost.state == GhostState::DEAD) continue;
            if (ghost.x == _startX && ghost.y == _startY) {
                if (ghost.state == GhostState::NORMAL) {
                    _isGameOver = true;
                } else if (ghost.state == GhostState::VULNERABLE) {
                    ghost.state = GhostState::DEAD;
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
                    if (ghost.x == x && ghost.y == y) {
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
   
                    if (currentGhost.state == GhostState::NORMAL && !_ghostImg.empty()) {
                        cell.imageData = _ghostImg.data();
                        cell.imageSize = _ghostImg.size();
                    } else if (currentGhost.state == GhostState::VULNERABLE && !_ghostVulnerableImg.empty()) {
                        cell.imageData = _ghostVulnerableImg.data();
                        cell.imageSize = _ghostVulnerableImg.size();
                        cell.fg = Colors::LightBlue;
                    } else if ((currentGhost.state == GhostState::DEAD || currentGhost.state == GhostState::RESPAWNING) && !_ghostDeadImg.empty()) {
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
            if (ghost.state == GhostState::RESPAWNING) {
                ghost.respawnTimer += deltaTime;
                if (ghost.respawnTimer >= 5.0f) {
                    ghost.state = GhostState::NORMAL;
                    ghost.respawnTimer = 0.0f;
                }
            }
        }

        _ghostMoveTimer += deltaTime;
        if (_ghostMoveTimer < _ghostMoveSpeed) return; 
        _ghostMoveTimer = 0.0f;

        int gridWidth = _map[0].size();
        int gridHeight = _map.size();

        for (auto& ghost : _ghosts) {
            if (ghost.state == GhostState::RESPAWNING) {
                continue; 
            }

            std::vector<Direction> possibleDirs;
            
            auto checkAndAddDir = [&](Direction dir, Direction oppositeDir, int dx, int dy) {
                if (ghost.dir == oppositeDir) return;
                
                int testX = ghost.x + dx;
                int testY = ghost.y + dy;
       
                if (testX < 0) testX = gridWidth - 1;
                if (testX >= gridWidth) testX = 0;

                bool isOccupied = false;
                if (ghost.state != GhostState::DEAD && ghost.state != GhostState::RESPAWNING) {
                    for (const auto& otherGhost : _ghosts) {
                        if (otherGhost.id != ghost.id && otherGhost.x == testX && otherGhost.y == testY && 
                            otherGhost.state != GhostState::DEAD && otherGhost.state != GhostState::RESPAWNING) {
                            isOccupied = true;
                            break;
                        }
                    }
                }

                bool isWall = (_map[testY][testX] == TileType::WALL);
                if (ghost.state == GhostState::DEAD) {
                    isWall = false; 
                }

                if (testY >= 0 && testY < gridHeight && !isWall && !isOccupied) {
                    possibleDirs.push_back(dir);
                }
            };

            checkAndAddDir(Direction::UP, Direction::DOWN, 0, -1);
            checkAndAddDir(Direction::DOWN, Direction::UP, 0, 1);
            checkAndAddDir(Direction::LEFT, Direction::RIGHT, -1, 0);
            checkAndAddDir(Direction::RIGHT, Direction::LEFT, 1, 0);

            if (possibleDirs.empty()) {
                if (ghost.dir == Direction::UP) possibleDirs.push_back(Direction::DOWN);
                else if (ghost.dir == Direction::DOWN) possibleDirs.push_back(Direction::UP);
                else if (ghost.dir == Direction::LEFT) possibleDirs.push_back(Direction::RIGHT);
                else if (ghost.dir == Direction::RIGHT) possibleDirs.push_back(Direction::LEFT);
            }

            int targetX = _startX;
            int targetY = _startY;

            if (ghost.state == GhostState::DEAD) {
                bool found = false;
                for (int y = 0; y < gridHeight && !found; ++y) {
                    for (int x = 0; x < gridWidth && !found; ++x) {
                        if (_map[y][x] == TileType::GHOST_ZONE) {
                            targetX = x; 
                            targetY = y;
                            found = true; 
                        }
                    }
                }
            } 
            else if (_map[ghost.y][ghost.x] == TileType::GHOST_ZONE) {
                targetX = ghost.x;
                targetY = ghost.y - 4;
            } 
            else if (ghost.state == GhostState::NORMAL) {
                if (ghost.id == 0) { targetX = _startX; targetY = _startY; }
                else if (ghost.id == 1) { targetX = _startX; targetY = _startY - 3; }
                else if (ghost.id == 2) { targetX = _startX + 3; targetY = _startY; }
                else if (ghost.id == 3) { targetX = _startX; targetY = _startY + 3; }
            }

            Direction bestDir = possibleDirs[0];
            int minDistance = 999999;

            for (Direction dir : possibleDirs) {
                int nextX = ghost.x; int nextY = ghost.y;
                if (dir == Direction::UP) nextY--;
                else if (dir == Direction::DOWN) nextY++;
                else if (dir == Direction::LEFT) nextX--;
                else if (dir == Direction::RIGHT) nextX++;

                int distance = std::abs(nextX - targetX) + std::abs(nextY - targetY);
                if (ghost.state == GhostState::VULNERABLE) distance = -distance; 

                if (distance < minDistance) {
                    minDistance = distance;
                    bestDir = dir;
                }
            }

            int prevGhostX = ghost.x;
            int prevGhostY = ghost.y; 

            ghost.dir = bestDir;
            if (ghost.dir == Direction::UP) ghost.y--;
            else if (ghost.dir == Direction::DOWN) ghost.y++;
            else if (ghost.dir == Direction::LEFT) ghost.x--;
            else if (ghost.dir == Direction::RIGHT) ghost.x++;

            if (ghost.x < 0) ghost.x = gridWidth - 1;
            else if (ghost.x >= gridWidth) ghost.x = 0;
            
            if (ghost.state == GhostState::DEAD && _map[ghost.y][ghost.x] == TileType::GHOST_ZONE) {
                ghost.state = GhostState::RESPAWNING;
                ghost.respawnTimer = 0.0f;
            }

            bool isExactHit = (ghost.x == _startX && ghost.y == _startY);
            bool isSwapHit = (ghost.x == _prevX && ghost.y == _prevY && prevGhostX == _startX && prevGhostY == _startY);

            if (isExactHit || isSwapHit) {
                if (ghost.state == GhostState::NORMAL) {
                    _isGameOver = true;
                } else if (ghost.state == GhostState::VULNERABLE) {
                    ghost.state = GhostState::DEAD;
                    _score += 200;
                    if (ghost.dir == Direction::UP) ghost.dir = Direction::DOWN;
                    else if (ghost.dir == Direction::DOWN) ghost.dir = Direction::UP;
                    else if (ghost.dir == Direction::LEFT) ghost.dir = Direction::RIGHT;
                    else if (ghost.dir == Direction::RIGHT) ghost.dir = Direction::LEFT;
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

    std::vector<unsigned char> Pacman::loadFile(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) {
            std::cerr << "Attention: Impossible de charger l'image " << path << std::endl;
            return {};
        }
        return std::vector<unsigned char>((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    }
}

extern "C" {
    Arcade::IGameModule* createGame() {
        return new Arcade::Pacman();
    }

    void destroyGame(Arcade::IGameModule* game) {
        delete game;
    }
}