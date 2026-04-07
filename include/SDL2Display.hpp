/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** SDM2Display.hpp
*/

#pragma once
#include "IDisplayModule.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include <string>
#include <SDL2/SDL_image.h>
#include <unordered_map>

namespace Arcade {

class SDL2Display : public IDisplayModule {
public:
    SDL2Display();
    ~SDL2Display() override;

    void init(const std::string& title) override;
    void close() override;
    void clear() override;
    void display() override;
    bool isOpen() const override;

    std::vector<Key> getKeys() override;
    std::string getTextInput() override;

    std::vector<MouseEvent> getMouseEvents() override;
    std::pair<float, float> getMousePosition() const override;
    bool hasMouseMoved() const override;

    void drawGrid(const std::vector<Cell>& cells, int gridWidth, int gridHeight,
                  float x1, float y1, float x2, float y2,
                  int focusX = -1, int focusY = -1,
                  const GridStyle& style = {}) override;

    void drawText(const std::string& text, float relativeX, float relativeY,
                  const Color& fg, const Color* bg = nullptr, float scale = 1.0f) override;

    void drawLine(char c, float x1, float x2, float y,
                  const Color& fg, const Color& bg, float scale = 1.0f) override;

    void drawRect(float x1, float y1, float x2, float y2, const Color& color) override;

    std::string getName() const override { return "SDL2"; }

    void playMusic(const unsigned char* data, unsigned int size, bool loop = true) override;
    void playSound(const unsigned char* data, unsigned int size) override;
    void stopMusic() override;
    void setVolume(int percent) override;

    bool supportsImages() const override {return true;}
    void clearImageCache() override;

private:
    bool _isOpen;
    int _width;
    int _height;
    
    SDL_Window* _window;
    SDL_Renderer* _renderer;
    TTF_Font* _font;

    std::string _inputBuffer;

    Key mapSdlKeyToArcade(SDL_Keycode keycode);
    SDL_Color toSdlColor(const Color& color) const;

    Mix_Music* _currentMusic = nullptr;
    std::vector<Mix_Chunk*> _soundChunks;

    std::vector<MouseEvent> _mouseEvents;
    std::pair<float, float> _mousePos = {-1.0f, -1.0f};
    bool _mouseMoved = false;

    float _lastGridStartX = 0.0f;
    float _lastGridStartY = 0.0f;
    float _lastGridCellW = 0.0f;
    float _lastGridCellH = 0.0f;
    int _lastGridCols = 0;
    int _lastGridRows = 0;

    void handleKeyDown(const SDL_Event& event, std::vector<Key>& keys);
    void handleTextInput(const SDL_Event& event);
    void handleMouseMotion(const SDL_Event& event);
    void handleMouseButtonDown(const SDL_Event& event);

    std::unordered_map<const unsigned char*, SDL_Texture*> _textureCache;
    SDL_Texture* getTextureFromData(const unsigned char* data, unsigned int size);
};

}