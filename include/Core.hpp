/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Core.hpp
*/

#pragma once
#include <string>
#include <stdexcept>
#include <memory>
#include "IDisplayModule.hpp"
#include "DLLoader.hpp"
#include <vector>
#include <filesystem>
#include <chrono>
#include "IGameModule.hpp"

namespace Arcade {
    class Core {
    public:
        Core(const std::string& displayLibPath);
        ~Core();
        void run();

    private:
        void loadDisplayLib(const std::string& path);
        std::unique_ptr<DLLoader<IDisplayModule>> _displayLoader;
        IDisplayModule* _display;

        void displayMenu(float mouseX, float mouseY);
        std::string cleanLibName(const std::string& name) const;
        void displayGamesColumn(float mouseX, float mouseY);
        void displayGraphicsColumn(float mouseX, float mouseY);
        void displayPreviewColumn();

        void findAvailableLibraries();

        struct GameMetadata {
            std::string fileName;
            std::string cleanName;
            std::vector<unsigned char> previewImage;
            int highScore = 0;
        };

        std::vector<std::string> _graphicalLibs;
        std::vector<GameMetadata> _gameLibs;
        std::string _playerName;
        size_t _selectedGameIndex = 0;
        size_t _selectedGraphicIndex = 0;
        bool _isSelectingGame = true;

        std::unique_ptr<DLLoader<IGameModule>> _gameLoader;
        IGameModule* _game = nullptr;
        bool _isPlaying = false;
        std::chrono::time_point<std::chrono::steady_clock> _lastTime;
    };
}