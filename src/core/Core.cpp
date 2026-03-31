/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Core.cpp
*/

#include "Core.hpp"
#include <iostream>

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

    void Core::run() {
        while (_display->isOpen()) {
            
            auto keys = _display->getKeys();
            for (auto key : keys) {
                if (key == Key::ESCAPE) {
                    _display->close(); 
                }
            }
            if (!_display->isOpen()) {
                break;
            }

            _display->clear();
            _display->drawText("Hello Arcade !", 0.5f, 0.5f, Colors::Cyan);
            _display->display();
        }
    }
}