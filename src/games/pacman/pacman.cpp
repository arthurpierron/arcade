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
        _isMouthOpen = true;
        _pacmanOpenImg = loadFile("assets/pacman/open.png");
        _pacmanClosedImg = loadFile("assets/pacman/close.png");
        _wallImg = loadFile("assets/pacman/wall.png");
        _pacgumImg = loadFile("assets/pacman/pacgum.png");
        _superPacgumImg = loadFile("assets/pacman/super_pacgum.png");
        _ghostDoor = loadFile("assets/pacman/ghostdoor.png");
        loadMap();
    }

    void Pacman::loadMap() {
        _map.clear();
        _pacgumsLeft = 0;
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
                } 
                else if (tileDictionary.find(c) != tileDictionary.end()) {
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
                _startX = testX;
                _startY = testY;
            } 
            else {
                getTargetPos(_currentDir, testX, testY);
                if (!isWall(testX, testY)) {
                    _startX = testX;
                    _startY = testY;
                } else {
                    _currentDir = Direction::NONE;
                }
            }

            TileType currentTile = _map[_startY][_startX];
            if (currentTile == TileType::PACGUM || currentTile == TileType::SUPER_PACGUM) {
                _score += (currentTile == TileType::PACGUM) ? 10 : 50;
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
    }

    void Pacman::render(IDisplayModule& display) {
        if (_map.empty() || _map[0].empty()) return; 

        int gridHeight = _map.size();
        int gridWidth = _map[0].size();
        std::vector<Cell> gridCells;

        for (int y = 0; y < gridHeight; ++y) {
            for (int x = 0; x < gridWidth; ++x) {
                Cell cell; 
                cell.imageData = nullptr;
                cell.imageSize = 0;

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