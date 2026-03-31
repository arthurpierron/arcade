/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Core.cpp
*/

#include "Core.hpp"
#include <iostream>
#include <fstream>

namespace Arcade {

    Core::Core(const std::string& displayLibPath) : _display(nullptr) {
        // On charge l'image en mémoire (crée bien un dossier assets avec ton image !)
        _bgImageData = readBinaryFile("./assets/background.png");
        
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
        // --- 1. LE FOND GLOBAL ---
        if (_display->supportsImages() && !_bgImageData.empty()) {
            // Si l'affichage gère les images, on crée une "grille" d'une seule case
            std::vector<Cell> bgCells(1);
            bgCells[0].imageData = _bgImageData.data(); // On donne nos octets
            bgCells[0].imageSize = _bgImageData.size();
            
            // On demande de dessiner cette case sur tout l'écran (0.0 à 1.0)
            _display->drawGrid(bgCells, 1, 1, 0.0f, 0.0f, 1.0f, 1.0f);
        } else {
            // Mode "Ncurses" (ou si l'image est introuvable) : on met juste un beau fond sombre
            _display->drawRect(0.0f, 0.0f, 1.0f, 1.0f, {10, 10, 25, 255});
        }

        // --- 2. LE TITRE PRINCIPAL ---
        _display->drawText("SELECT YOUR GAME!", 0.5f, 0.08f, Colors::White, nullptr, 2.0f);

        // --- 3. L'EN-TÊTE (Joueur à gauche, Score à droite) ---
        // Joueur
        _display->drawText("ENTER YOUR NAME:", 0.25f, 0.15f, Colors::Yellow, nullptr, 1.0f);
        _display->drawRect(0.1f, 0.18f, 0.4f, 0.23f, {0, 50, 100, 255}); // Cadre bleu
        _display->drawText(_playerName + "_", 0.25f, 0.205f, Colors::Green, nullptr, 1.2f);

        // Score
        _display->drawText("HIGH SCORE", 0.75f, 0.15f, Colors::Yellow, nullptr, 1.0f);
        _display->drawRect(0.6f, 0.18f, 0.9f, 0.23f, {50, 0, 20, 255}); // Cadre rouge sombre
        _display->drawText("1 0 0 5 0 0", 0.75f, 0.205f, Colors::Yellow, nullptr, 1.5f);

        // --- 4. LA GRILLE DES JEUX (Les 4 vignettes) ---
        // On calcule la position pour 2 colonnes
        int columns = 2;
        float boxWidth = 0.35f;
        float boxHeight = 0.20f;
        float startX = 0.125f; // Pour centrer les deux colonnes (0.125 + 0.35 + 0.05 + 0.35 = 0.875)
        float startY = 0.35f;
        float gapX = 0.05f;
        float gapY = 0.05f;

        for (size_t i = 0; i < _gameLibs.size(); ++i) {
            // Calcul mathématique de la ligne et de la colonne
            int col = i % columns;
            int row = i / columns;

            // Coordonnées du bloc
            float x1 = startX + col * (boxWidth + gapX);
            float y1 = startY + row * (boxHeight + gapY);
            float x2 = x1 + boxWidth;
            float y2 = y1 + boxHeight;
            float centerX = x1 + (boxWidth / 2.0f);
            float centerY = y1 + (boxHeight / 2.0f);

            // SI SÉLECTIONNÉ : On dessine un grand cadre jaune "néon" derrière
            if (i == _selectedGameIndex) {
                _display->drawRect(x1 - 0.01f, y1 - 0.015f, x2 + 0.01f, y2 + 0.015f, Colors::Yellow);
            }
            if (!_display->isOpen()) {
                break;
            }

            // LE CADRE DU JEU (L'emplacement de la future image)
            // On utilise une couleur différente pour chaque jeu pour donner l'illusion d'images différentes
            Color bgColor = (i % 2 == 0) ? Colors::DarkGray : Colors::Gray; 
            _display->drawRect(x1, y1, x2, y2, bgColor);

            // Le nom du jeu par dessus
            _display->drawText(_gameLibs[i], centerX, centerY, Colors::White, nullptr, 1.2f);
        }

        // --- 5. INSTRUCTIONS EN BAS ---
        _display->drawText("PRESS ENTER TO START", 0.5f, 0.9f, Colors::Red, nullptr, 1.5f);
        _display->drawText("Use ARROWS to navigate | ESC to quit", 0.5f, 0.95f, Colors::Gray);
    }

    // Ajoute cette fonction tout en bas de ton Core.cpp
    std::vector<unsigned char> Core::readBinaryFile(const std::string& filepath) {
        // On ouvre le fichier en mode binaire à la fin (ate) pour avoir sa taille
        std::ifstream file(filepath, std::ios::binary | std::ios::ate);
        if (!file.is_open()) {
            return {}; // Si le fichier n'existe pas, on renvoie vide
        }
        
        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg); // On revient au début
        
        std::vector<unsigned char> buffer(size);
        if (file.read(reinterpret_cast<char*>(buffer.data()), size)) {
            return buffer;
        }
        return {};
    }

    void Core::run() {
            _graphicalLibs = {"arcade_ncurses.so", "arcade_sdl2.so"};
            _gameLibs = {"arcade_pacman.so", "arcade_snake.so"}; // 2 jeux pour le test
            _playerName = "";
            _selectedGameIndex = 0; // On commence sur le premier jeu

            while (_display->isOpen()) {
                auto keys = _display->getKeys();
                for (auto key : keys) {
                    if (key == Key::ESCAPE) {
                        _display->close(); 
                    } 
                    else if (key == Key::BACKSPACE && !_playerName.empty()) {
                        _playerName.pop_back(); 
                    }
                    // --- NOUVEAU : Navigation dans le menu ---
                    else if (key == Key::DOWN) {
                        if (_selectedGameIndex < _gameLibs.size() - 1)
                            _selectedGameIndex++;
                    }
                    else if (key == Key::UP) {
                        if (_selectedGameIndex > 0)
                            _selectedGameIndex--;
                    }
                }

                // Gestion du pseudo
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