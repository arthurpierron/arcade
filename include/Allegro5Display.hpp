/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Allegro5Display.hpp
*/

#pragma once
#include "IDisplayModule.hpp"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_memfile.h>
#include <vector>
#include <string>
#include <unordered_map>

namespace Arcade {

class Allegro5Display : public IDisplayModule {
public:
    Allegro5Display();
    ~Allegro5Display() override;

    void init(const std::string& title) override;
    void close() override;
    void clear() override;
    void display() override;
    bool isOpen() const override;

    // --- Input ---
    std::vector<Key> getKeys() override;
    std::string getTextInput() override;
    std::vector<MouseEvent> getMouseEvents() override;
    std::pair<float, float> getMousePosition() const override;
    bool hasMouseMoved() const override;

    // --- Rendering ---
    void drawGrid(const std::vector<Cell>& cells, int gridWidth, int gridHeight,
                  float x1, float y1, float x2, float y2,
                  int focusX = -1, int focusY = -1,
                  const GridStyle& style = {}) override;

    void drawText(const std::string& text, float relativeX, float relativeY,
                  const Color& fg, const Color* bg = nullptr, float scale = 1.0f) override;

    void drawLine(char c, float x1, float x2, float y,
                  const Color& fg, const Color& bg, float scale = 1.0f) override;

    void drawRect(float x1, float y1, float x2, float y2, const Color& color) override;

    // --- Images ---
    bool supportsImages() const override { return true; }
    void clearImageCache() override;

    // --- Audio ---
    void playMusic(const unsigned char* data, unsigned int size, bool loop = true) override;
    void playSound(const unsigned char* data, unsigned int size) override;
    void stopMusic() override;
    void setVolume(int percent) override;

    std::string getName() const override { return "Allegro5"; }

private:
    bool _isOpen;
    int _width;
    int _height;
    
    // Core Allegro
    ALLEGRO_DISPLAY* _display;
    ALLEGRO_EVENT_QUEUE* _eventQueue;
    ALLEGRO_FONT* _font;
    
    // Audio Allegro
    ALLEGRO_AUDIO_STREAM* _currentMusic;
    ALLEGRO_VOICE* _voice;
    ALLEGRO_MIXER* _mixer;
    std::vector<ALLEGRO_SAMPLE*> _soundChunks;

    // Input state
    std::string _inputBuffer;
    std::vector<MouseEvent> _mouseEvents;
    std::pair<float, float> _mousePos = {-1.0f, -1.0f};
    bool _mouseMoved = false;

    // Grid memory for mouse clicks
    float _lastGridStartX = 0.0f;
    float _lastGridStartY = 0.0f;
    float _lastGridCellW = 0.0f;
    float _lastGridCellH = 0.0f;
    int _lastGridCols = 0;
    int _lastGridRows = 0;

    // Image Cache
    std::unordered_map<const unsigned char*, ALLEGRO_BITMAP*> _textureCache;
    ALLEGRO_BITMAP* getTextureFromData(const unsigned char* data, unsigned int size);

    // Helpers
    Key mapAllegroKeyToArcade(int keycode);
    ALLEGRO_COLOR toAllegroColor(const Color& color) const;
    
    // Sub-methods for event handling
    void handleKeyDown(const ALLEGRO_EVENT& event, std::vector<Key>& keys);
    void handleMouseMotion(const ALLEGRO_EVENT& event);
    void handleMouseButtonDown(const ALLEGRO_EVENT& event);
};

} // namespace Arcade