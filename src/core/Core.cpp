/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Core.cpp
*/

#include "Core.hpp"
#include <iostream>
#include <algorithm>

namespace Arcade {

    Core::Core(const std::string& displayLibPath) : _display(nullptr) {
        loadDisplayLib(displayLibPath);
    }

    Core::~Core() {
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

    void Core::displayMenu() {
        _display->drawRect(0.0f, 0.0f, 1.0f, 1.0f, Colors::Black);

        _display->drawLine('=', 0.1f, 0.9f, 0.05f, Colors::Cyan, Colors::Blue);
        _display->drawText("A R C A D E   M E N U", 0.5f, 0.10f, Colors::Yellow, nullptr, 2.0f);
        _display->drawLine('=', 0.1f, 0.9f, 0.15f, Colors::Cyan, Colors::Blue);

        _display->drawText("PLAYER: " + _playerName + "_", 0.25f, 0.25f, Colors::Green, nullptr, 1.2f);
        _display->drawText("HIGH SCORE: 9999", 0.75f, 0.25f, Colors::Red, nullptr, 1.2f);

        _display->drawLine('-', 0.1f, 0.9f, 0.35f, Colors::DarkGray, Colors::Black);

        _display->drawText("SELECT GAME", 0.5f, 0.45f, Colors::White, nullptr, 1.5f);

        float yPos = 0.55f;
        for (size_t i = 0; i < _gameLibs.size(); ++i) {
            
            std::string cleanName = _gameLibs[i];
            size_t pos = cleanName.find("arcade_");
            if (pos != std::string::npos) cleanName.erase(pos, 7);
            pos = cleanName.rfind(".so");
            if (pos != std::string::npos) cleanName.erase(pos);
            for (auto &c : cleanName) c = std::toupper(c);
            if (i == _selectedGameIndex) {
                _display->drawText(">>  " + cleanName + "  <<", 0.5f, yPos, Colors::Cyan, nullptr, 1.5f);
            } else {
                _display->drawText("    " + cleanName + "    ", 0.5f, yPos, Colors::Gray, nullptr, 1.2f);
            }
            yPos += 0.08f;
        }
        _display->drawLine('=', 0.1f, 0.9f, 0.85f, Colors::Cyan, Colors::Blue);
        _display->drawText("ARROWS: Move  |  ENTER: Play  |  ESC: Quit", 0.5f, 0.92f, Colors::White);
    }

    void Core::run() {
        _graphicalLibs = {"arcade_ncurses.so", "arcade_sdl2.so"};
        _gameLibs = {"arcade_pacman.so", "arcade_snake.so"};
        _playerName = "";
        _selectedGameIndex = 0;

        while (_display->isOpen()) {
            auto keys = _display->getKeys();
            for (auto key : keys) {
                if (key == Key::ESCAPE) {
                    _display->close(); 
                } 
                else if (key == Key::BACKSPACE && !_playerName.empty()) {
                    _playerName.pop_back(); 
                }
                else if (key == Key::DOWN) {
                    if (_selectedGameIndex < _gameLibs.size() - 1)
                        _selectedGameIndex++;
                }
                else if (key == Key::UP) {
                    if (_selectedGameIndex > 0)
                        _selectedGameIndex--;
                }
            }
            if (!_display->isOpen()) {
                break;
            }

            std::string typedText = _display->getTextInput();
            if (_playerName.length() + typedText.length() <= 12) {
                _playerName += typedText;
            }

            _display->clear();
            displayMenu();
            _display->display();
        }
    }
}