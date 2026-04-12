/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Core.cpp
*/

#include "Core.hpp"
#include <iostream>
#include <algorithm>
#include <fstream>

namespace Arcade {

    Core::Core(const std::string& displayLibPath) : _display(nullptr) {
        loadDisplayLib(displayLibPath);
    }

    Core::~Core() {
        if (_game && _gameLoader) {
            _game->close();
            _gameLoader->destroyInstance(_game, "destroyGame");
        }
        if (_display && _displayLoader) {
            _display->close();
            _displayLoader->destroyInstance(_display, "destroyDisplay");
        }
    }

    void Core::loadDisplayLib(const std::string& path) {
        _displayLoader = std::make_unique<DLLoader<IDisplayModule>>(path);
        _display = _displayLoader->getInstance("createDisplay");
        _display->init("Arcade - Menu Principal");
    }

    void Core::findAvailableLibraries() {
        _graphicalLibs.clear();
        _gameLibs.clear();

        if (!std::filesystem::exists("./lib"))
            return;

        for (const auto& entry : std::filesystem::directory_iterator("./lib")) {
            if (entry.path().extension() == ".so") {
                std::string fullPath = entry.path().string();
                std::string fileName = entry.path().filename().string();

                void* handle = dlopen(fullPath.c_str(), RTLD_LAZY | RTLD_LOCAL);
                if (handle) {
                    if (dlsym(handle, "createDisplay")) {
                        _graphicalLibs.push_back(fileName);
                    }
                    else if (dlsym(handle, "createGame")) {
                        GameMetadata meta;
                        meta.fileName = fileName;
                        meta.cleanName = cleanLibName(fileName);
                        std::string scoreFileName = ".score_" + meta.cleanName;
                        std::ifstream scoreFile(scoreFileName);
                        if (scoreFile.is_open()) {
                            scoreFile >> meta.highScore;
                            scoreFile.close();
                        } else {
                            meta.highScore = 0;
                        }
                        void (*getPrev)(const unsigned char**, unsigned int*) = 
                            (void (*)(const unsigned char**, unsigned int*))dlsym(handle, "getPreviewData");
                        
                        if (getPrev) {
                            const unsigned char* data = nullptr;
                            unsigned int size = 0;
                            getPrev(&data, &size);
                            if (data && size > 0)
                                meta.previewImage.assign(data, data + size);
                        }
                        _gameLibs.push_back(meta);
                    }
                    dlclose(handle);
                }
            }
        }
    }

    std::string Core::cleanLibName(const std::string& name) const {
        std::string cleanName = name;
        size_t p = cleanName.find("arcade_");
        if (p != std::string::npos) cleanName.erase(p, 7);
        p = cleanName.rfind(".so");
        if (p != std::string::npos) cleanName.erase(p);
        for (auto &c : cleanName) c = std::toupper(c);
        return cleanName;
    }

    void Core::displayGamesColumn(float mouseX, float mouseY) {
        float gamesX1 = 0.05f, gamesX2 = 0.30f, gamesCenterX = 0.175f;
        _display->drawText("GAMES", gamesCenterX, 0.22f, _isSelectingGame ? Colors::Yellow : Colors::Gray, nullptr, 1.5f);
        
        float yStart = 0.28f, itemHeight = 0.06f, gap = 0.02f;

        for (size_t i = 0; i < _gameLibs.size(); ++i) {
            float yPos1 = yStart + i * (itemHeight + gap);
            float yPos2 = yPos1 + itemHeight;
            float yCenter = yPos1 + (itemHeight / 2.0f);
            
            bool isHovered = (mouseX >= gamesX1 && mouseX <= gamesX2 && mouseY >= yPos1 && mouseY <= yPos2);
            bool isSelected = (i == _selectedGameIndex);
            if (isHovered || (isSelected && _isSelectingGame)) {
                _display->drawRect(gamesX1, yPos1, gamesX2, yPos2, Colors::White);
                _display->drawText("> " + _gameLibs[i].cleanName, gamesCenterX, yCenter, Colors::Black, nullptr, 1.2f);
            } else {
                _display->drawRect(gamesX1, yPos1, gamesX2, yPos2, Colors::DarkGray);
                _display->drawText(_gameLibs[i].cleanName, gamesCenterX, yCenter, Colors::White, nullptr, 1.0f);
            }
        }
    }

    void Core::displayGraphicsColumn(float mouseX, float mouseY) {
        float libsX1 = 0.34f, libsX2 = 0.59f, libsCenterX = 0.465f;
        _display->drawText("GRAPHICS", libsCenterX, 0.22f, !_isSelectingGame ? Colors::Yellow : Colors::Gray, nullptr, 1.5f);

        float yStart = 0.28f, itemHeight = 0.06f, gap = 0.02f;

        for (size_t i = 0; i < _graphicalLibs.size(); ++i) {
            float yPos1 = yStart + i * (itemHeight + gap);
            float yPos2 = yPos1 + itemHeight;
            float yCenter = yPos1 + (itemHeight / 2.0f);

            bool isHovered = (mouseX >= libsX1 && mouseX <= libsX2 && mouseY >= yPos1 && mouseY <= yPos2);
            bool isSelected = (i == _selectedGraphicIndex);
            if (isHovered || (isSelected && !_isSelectingGame)) {
                _display->drawRect(libsX1, yPos1, libsX2, yPos2, Colors::White);
                _display->drawText("> " + cleanLibName(_graphicalLibs[i]), libsCenterX, yCenter, Colors::Black, nullptr, 1.2f);
            } else {
                _display->drawRect(libsX1, yPos1, libsX2, yPos2, Colors::DarkGray);
                _display->drawText(cleanLibName(_graphicalLibs[i]), libsCenterX, yCenter, Colors::White, nullptr, 1.0f);
            }
        }
    }

    void Core::displayPreviewColumn() {
        float rightBoxX1 = 0.63f, rightBoxX2 = 0.95f, rightCenterX = 0.79f;
        
        if (_gameLibs.empty()) {
            _display->drawText("None", rightCenterX, 0.25f, Colors::Yellow, nullptr, 1.5f);
            return;
        }
        const auto& currentMeta = _gameLibs[_selectedGameIndex];
        _display->drawText(currentMeta.cleanName, rightCenterX, 0.25f, Colors::Yellow, nullptr, 1.5f);
        if (!currentMeta.previewImage.empty()) {
            std::vector<Arcade::Cell> previewGrid(1);
            previewGrid[0].imageData = currentMeta.previewImage.data();
            previewGrid[0].imageSize = currentMeta.previewImage.size();
            
            _display->drawGrid(previewGrid, 1, 1, rightBoxX1, 0.31f, rightBoxX2, 0.65f);
        } else {
            _display->drawRect(rightBoxX1, 0.31f, rightBoxX2, 0.65f, Colors::Black);
            _display->drawText("NO PREVIEW", rightCenterX, 0.48f, Colors::DarkGray);
        }
        _display->drawRect(rightBoxX1, 0.7f, rightBoxX2, 0.85f, {40, 40, 40, 255});
        _display->drawText("HIGH SCORE", rightCenterX, 0.74f, Colors::Cyan, nullptr, 1.0f);
        
        std::string scoreStr = std::to_string(currentMeta.highScore);
        _display->drawText(scoreStr, rightCenterX, 0.8f, Colors::White, nullptr, 1.5f);
    }

    void Core::displayMenu(float mouseX, float mouseY) {
        _display->drawRect(0.0f, 0.0f, 1.0f, 1.0f, {15, 10, 25, 255});
        _display->drawText("ARCADE SELECTION", 0.5f, 0.08f, Colors::Cyan, nullptr, 2.0f);
        _display->drawText("PLAYER: " + _playerName + "_", 0.5f, 0.15f, Colors::White, nullptr, 1.2f);

        displayGamesColumn(mouseX, mouseY);
        displayGraphicsColumn(mouseX, mouseY);
        displayPreviewColumn();

        _display->drawText("LEFT/RIGHT: Switch List | UP/DOWN: Select | ENTER: Play", 0.5f, 0.95f, Colors::Gray);
    }

    void Core::run() {
        findAvailableLibraries();
        
        _playerName = "";
        _selectedGameIndex = 0;
        _selectedGraphicIndex = 0;
        float mouseX = -1.0f;
        float mouseY = -1.0f;
        _isSelectingGame = true; 
        _isPlaying = false;
        _lastTime = std::chrono::steady_clock::now();

        while (_display->isOpen()) {
            auto currentTime = std::chrono::steady_clock::now();
            float deltaTime = std::chrono::duration<float>(currentTime - _lastTime).count();
            _lastTime = currentTime;

            auto keys = _display->getKeys();

            if (!_isPlaying) {
                for (auto key : keys) {
                    if (key == Key::ESCAPE) {
                        _display->close(); 
                        return;
                    } 
                    else if (key == Key::BACKSPACE && !_playerName.empty()) {
                        _playerName.pop_back(); 
                    }
                    else if (key == Key::LEFT || key == Key::RIGHT) {
                        _isSelectingGame = !_isSelectingGame;
                    }
                    else if (key == Key::DOWN) {
                        if (_isSelectingGame && !_gameLibs.empty() && _selectedGameIndex < _gameLibs.size() - 1)
                            _selectedGameIndex++;
                        else if (!_isSelectingGame && !_graphicalLibs.empty() && _selectedGraphicIndex < _graphicalLibs.size() - 1)
                            _selectedGraphicIndex++;
                    }
                    else if (key == Key::UP) {
                        if (_isSelectingGame && _selectedGameIndex > 0)
                            _selectedGameIndex--;
                        else if (!_isSelectingGame && _selectedGraphicIndex > 0)
                            _selectedGraphicIndex--;
                    }
                    else if (key == Key::ENTER) {
                        if (!_gameLibs.empty() && !_graphicalLibs.empty()) {
                            std::string graphicPath = "./lib/" + _graphicalLibs[_selectedGraphicIndex];
                            if (_display) {
                                _display->close();
                                _displayLoader->destroyInstance(_display, "destroyDisplay");
                            }
                            loadDisplayLib(graphicPath);
                            std::string gamePath = "./lib/" + _gameLibs[_selectedGameIndex].fileName;
                            _gameLoader = std::make_unique<DLLoader<IGameModule>>(gamePath);
                            _game = _gameLoader->getInstance("createGame");
                            _game->init();
                            _isPlaying = true;
                            _lastTime = std::chrono::steady_clock::now(); 
                            break;
                        }
                    }
                }

                auto mouseEvents = _display->getMouseEvents();
                for (const auto& event : mouseEvents) {
                    mouseX = event.relativeX;
                    mouseY = event.relativeY;
                    if (event.button == Key::MOUSE_LEFT) {
                        float mx = event.relativeX;
                        float my = event.relativeY;
                        float yStart = 0.28f, itemHeight = 0.06f, gap = 0.02f;
                        if (mx >= 0.05f && mx <= 0.30f) {
                            for (size_t i = 0; i < _gameLibs.size(); ++i) {
                                float yPos1 = yStart + i * (itemHeight + gap);
                                float yPos2 = yPos1 + itemHeight;
                                if (my >= yPos1 && my <= yPos2) {
                                    _isSelectingGame = true; 
                                    _selectedGameIndex = i;
                                    break;
                                }
                            }
                        }
                        else if (mx >= 0.34f && mx <= 0.59f) {
                            for (size_t i = 0; i < _graphicalLibs.size(); ++i) {
                                float yPos1 = yStart + i * (itemHeight + gap);
                                float yPos2 = yPos1 + itemHeight;
                                
                                if (my >= yPos1 && my <= yPos2) {
                                    _isSelectingGame = false;
                                    _selectedGraphicIndex = i;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (!_display->isOpen())
                    break;
                std::string typedText = _display->getTextInput();
                if (_playerName.length() + typedText.length() <= 12) {
                    _playerName += typedText;
                }

                _display->clear();
                displayMenu(mouseX, mouseY);
                _display->display();

            } else {
                for (auto key : keys) {
                    if (key == Key::ESCAPE) {
                        _game->close();
                        _gameLoader->destroyInstance(_game, "destroyGame");
                        _game = nullptr;
                        _gameLoader.reset();
                        _isPlaying = false;
                    }
                    else if (key == Key::N) {
                        if (!_graphicalLibs.empty()) {
                            _display->close();
                            _displayLoader->destroyInstance(_display, "destroyDisplay");
                            _display = nullptr;

                            _selectedGraphicIndex = (_selectedGraphicIndex + 1) % _graphicalLibs.size();
                            std::string graphicPath = "./lib/" + _graphicalLibs[_selectedGraphicIndex];
                            loadDisplayLib(graphicPath);
                            break; 
                        }
                    }
                    else if (key == Key::G) {
                        if (!_gameLibs.empty()) {
                            _game->close();
                            _gameLoader->destroyInstance(_game, "destroyGame");
                            _game = nullptr;
                            _selectedGameIndex = (_selectedGameIndex + 1) % _gameLibs.size();
                            std::string gamePath = "./lib/" + _gameLibs[_selectedGameIndex].fileName;
                            _gameLoader = std::make_unique<DLLoader<IGameModule>>(gamePath);
                            _game = _gameLoader->getInstance("createGame");
                            _game->init();
                            break; 
                        }
                    }
                    else if (key == Key::R) {
                        if (!_gameLibs.empty()) {
                            _game->close();
                            _gameLoader->destroyInstance(_game, "destroyGame");
                            _game = nullptr;
                            std::string gamePath = "./lib/" + _gameLibs[_selectedGameIndex].fileName;
                            _gameLoader = std::make_unique<DLLoader<IGameModule>>(gamePath);
                            _game = _gameLoader->getInstance("createGame");
                            _game->init();
                            break; 
                        }
                    }
                }
                if (_isPlaying) {
                    auto mouseEvents = _display->getMouseEvents();
                    for (const auto& event : mouseEvents)
                        _game->onMouseEvent(event);
                    _game->update(deltaTime, keys);
                    _display->clear();
                    _game->render(*_display);
                    std::string currentLib = cleanLibName(_graphicalLibs[_selectedGraphicIndex]);
                    std::string currentGame = _gameLibs[_selectedGameIndex].cleanName;
                    
                    _display->drawText("Lib: " + currentLib + " [N] | Game: " + currentGame + " [G] | Restart [R]", 0.5f, 0.98f, Colors::Yellow, nullptr, 1.0f);
                    _display->display();
                    if (_game->isGameOver()) {
                        int finalScore = _game->getScore();
                        if (finalScore > _gameLibs[_selectedGameIndex].highScore) {
                            _gameLibs[_selectedGameIndex].highScore = finalScore;
                            std::string scoreFileName = ".score_" + _gameLibs[_selectedGameIndex].cleanName;
                            std::ofstream scoreFile(scoreFileName);
                            if (scoreFile.is_open()) {
                                scoreFile << finalScore;
                                scoreFile.close();
                            }
                        }
                        _game->close();
                        _gameLoader->destroyInstance(_game, "destroyGame");
                        _game = nullptr;
                        _gameLoader.reset();
                        _isPlaying = false;
                    }
                }
            }
        }
    }
}