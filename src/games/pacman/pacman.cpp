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
    Pacman::Pacman() : _startX(0), _startY(0), _score(0), _isGameOver(false), _hasWon(false) {}

    void Pacman::init() {
        _score = 0;
        _isGameOver = false;
        _hasWon = false;
        _pacmanImg = loadFile("assets/pacman/pacman.png");
        _wallImg = loadFile("assets/pacman/wall.png");
        _pacgumImg = loadFile("assets/pacman/pacgum.png");
        _superPacgumImg = loadFile("assets/pacman/super_pacgum.png");
        _ghostDoor = loadFile("assets/pacman/ghostdoor.png");
        loadMap();
    }

    void Pacman::loadMap() {
        _map.clear();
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
                } 
                else {
                    row.push_back(TileType::EMPTY);
                }
            }
            _map.push_back(row);
            y++;
        }
    }

    void Pacman::close() {
        // Rien de spécial à fermer pour le moment
    }

    void Pacman::update(float deltaTime, const std::vector<Key>& keys) {
        (void)deltaTime;
        (void)keys;
        // La logique des déplacements et timers viendra ici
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
                    if (!_pacmanImg.empty()) {
                        cell.imageData = _pacmanImg.data();
                        cell.imageSize = _pacmanImg.size();
                    }
                } 
                else {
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