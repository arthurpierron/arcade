/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** Allegro5Display.cpp
*/

#include "Allegro5Display.hpp"
#include <iostream>

namespace Arcade {

Allegro5Display::Allegro5Display() : _isOpen(false), _width(1280), _height(720),
    _display(nullptr), _eventQueue(nullptr), _font(nullptr),
    _currentMusic(nullptr), _voice(nullptr), _mixer(nullptr) {}

Allegro5Display::~Allegro5Display() {
    close();
}

void Allegro5Display::init(const std::string& title) {
    if (!al_is_system_installed()) {
        if (!al_install_system(ALLEGRO_VERSION_INT, NULL)) {
            std::cerr << "Erreur: Impossible d'initialiser Allegro 5" << std::endl;
            return;
        }
    }
    al_init_primitives_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_init_image_addon();
    
    if (!al_is_keyboard_installed())
        al_install_keyboard();
    if (!al_is_mouse_installed())
        al_install_mouse();
    
    if (!al_is_audio_installed()) {
        if (al_install_audio() && al_init_acodec_addon()) {
            al_reserve_samples(8);
        }
    }

    al_set_new_display_flags(ALLEGRO_WINDOWED | ALLEGRO_RESIZABLE);
    _display = al_create_display(_width, _height);
    if (!_display)
        return;
    
    al_set_window_title(_display, title.c_str());

    _eventQueue = al_create_event_queue();
    
    al_register_event_source(_eventQueue, al_get_display_event_source(_display));
    if (al_is_keyboard_installed())
        al_register_event_source(_eventQueue, al_get_keyboard_event_source());
    if (al_is_mouse_installed())
        al_register_event_source(_eventQueue, al_get_mouse_event_source());

    _font = al_load_ttf_font("assets/police.otf", 24, 0);
    if (!_font)
        std::cerr << "Attention: Impossible de charger assets/police.otf" << std::endl;

    al_set_blender(ALLEGRO_ADD, ALLEGRO_ALPHA, ALLEGRO_INVERSE_ALPHA);
    _isOpen = true;
}

void Allegro5Display::close() {
    if (_isOpen) {
        clearImageCache();
        stopMusic();
        
        for (auto sample : _soundChunks)
            al_destroy_sample(sample);
        _soundChunks.clear();

        if (_font) {
            al_destroy_font(_font);
            _font = nullptr;
        }

        if (_eventQueue) {
            if (_display) al_unregister_event_source(_eventQueue, al_get_display_event_source(_display));
            if (al_is_keyboard_installed()) al_unregister_event_source(_eventQueue, al_get_keyboard_event_source());
            if (al_is_mouse_installed()) al_unregister_event_source(_eventQueue, al_get_mouse_event_source());
            
            al_destroy_event_queue(_eventQueue);
            _eventQueue = nullptr;
        }

        if (_display) {
            al_destroy_display(_display);
            _display = nullptr;
        }
        
        _isOpen = false;
    }
}

void Allegro5Display::clear() {
    al_clear_to_color(al_map_rgb(0, 0, 0));
}

void Allegro5Display::display() {
    al_flip_display();
}

bool Allegro5Display::isOpen() const {
    return _isOpen;
}

std::vector<Key> Allegro5Display::getKeys() {
    std::vector<Key> keys;
    ALLEGRO_EVENT event;

    _mouseEvents.clear();
    _mouseMoved = false;

    while (al_get_next_event(_eventQueue, &event)) {
        switch (event.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                _isOpen = false;
                break;
                
            case ALLEGRO_EVENT_KEY_DOWN:
                handleKeyDown(event, keys);
                break;
                
            case ALLEGRO_EVENT_KEY_CHAR:
                if (event.keyboard.unichar > 31 && event.keyboard.unichar < 127)
                    _inputBuffer += static_cast<char>(event.keyboard.unichar);
                break;

            case ALLEGRO_EVENT_MOUSE_AXES:
                handleMouseMotion(event);
                break;

            case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
                handleMouseButtonDown(event);
                break;
        }
    }
    return keys;
}

void Allegro5Display::handleKeyDown(const ALLEGRO_EVENT& event, std::vector<Key>& keys) {
    Key mappedKey = mapAllegroKeyToArcade(event.keyboard.keycode);
    if (mappedKey != Key::NONE) {
        keys.push_back(mappedKey);
    }
}

void Allegro5Display::handleMouseMotion(const ALLEGRO_EVENT& event) {
    _mousePos.first = static_cast<float>(event.mouse.x) / _width;
    _mousePos.second = static_cast<float>(event.mouse.y) / _height;
    _mouseMoved = true;

    MouseEvent mEvent;
    mEvent.relativeX = _mousePos.first;
    mEvent.relativeY = _mousePos.second;
    mEvent.button = Key::NONE;
    
    mEvent.gridX = -1;
    mEvent.gridY = -1;
    if (_lastGridCols > 0 && _lastGridRows > 0) {
        float relGridX = mEvent.relativeX - _lastGridStartX;
        float relGridY = mEvent.relativeY - _lastGridStartY;
        
        if (relGridX >= 0 && relGridY >= 0 && 
            relGridX <= (_lastGridCellW * _lastGridCols) && 
            relGridY <= (_lastGridCellH * _lastGridRows)) {
            
            mEvent.gridX = static_cast<int>(relGridX / _lastGridCellW);
            mEvent.gridY = static_cast<int>(relGridY / _lastGridCellH);
        }
    }
    _mouseEvents.push_back(mEvent);
}

void Allegro5Display::handleMouseButtonDown(const ALLEGRO_EVENT& event) {
    MouseEvent mEvent;
    
    mEvent.relativeX = static_cast<float>(event.mouse.x) / _width;
    mEvent.relativeY = static_cast<float>(event.mouse.y) / _height;

    if (event.mouse.button == 1) mEvent.button = Key::MOUSE_LEFT;
    else if (event.mouse.button == 2) mEvent.button = Key::MOUSE_RIGHT;
    else if (event.mouse.button == 3) mEvent.button = Key::MOUSE_MIDDLE;
    else mEvent.button = Key::NONE;

    mEvent.gridX = -1;
    mEvent.gridY = -1;

    if (_lastGridCols > 0 && _lastGridRows > 0) {
        float relGridX = mEvent.relativeX - _lastGridStartX;
        float relGridY = mEvent.relativeY - _lastGridStartY;
        
        if (relGridX >= 0 && relGridY >= 0 && relGridX <= (_lastGridCellW * _lastGridCols) && relGridY <= (_lastGridCellH * _lastGridRows)) {
            mEvent.gridX = static_cast<int>(relGridX / _lastGridCellW);
            mEvent.gridY = static_cast<int>(relGridY / _lastGridCellH);
        }
    }
    
    _mouseEvents.push_back(mEvent);
}

std::string Allegro5Display::getTextInput() {
    std::string tmp = _inputBuffer;
    _inputBuffer.clear();
    return tmp;
}

std::vector<MouseEvent> Allegro5Display::getMouseEvents() { return _mouseEvents; }
std::pair<float, float> Allegro5Display::getMousePosition() const { return _mousePos; }
bool Allegro5Display::hasMouseMoved() const { return _mouseMoved; }

void Allegro5Display::drawGrid(const std::vector<Cell>& cells, int gridWidth, int gridHeight,
                               float x1, float y1, float x2, float y2,
                               int focusX, int focusY, const GridStyle& style) {
    (void)focusX;
    (void)focusY;
    (void)style;

    int startX = static_cast<int>(x1 * _width);
    int startY = static_cast<int>(y1 * _height);
    int drawWidth = static_cast<int>((x2 - x1) * _width);
    int drawHeight = static_cast<int>((y2 - y1) * _height);

    if (drawWidth <= 0 || drawHeight <= 0 || gridWidth <= 0 || gridHeight <= 0)
        return;

    _lastGridCols = gridWidth;
    _lastGridRows = gridHeight;
    _lastGridStartX = x1;
    _lastGridStartY = y1;
    _lastGridCellW = (x2 - x1) / gridWidth;
    _lastGridCellH = (y2 - y1) / gridHeight;

    float cellW = static_cast<float>(drawWidth) / gridWidth;
    float cellH = static_cast<float>(drawHeight) / gridHeight;

    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            int index = y * gridWidth + x;
            if (index < (int)cells.size()) {
                const Cell& cell = cells[index];
                
                float cx1 = startX + x * cellW;
                float cy1 = startY + y * cellH;
                float cx2 = cx1 + cellW;
                float cy2 = cy1 + cellH;

                if (cell.imageData != nullptr && cell.imageSize > 0) {
                    al_draw_filled_rectangle(cx1, cy1, cx2, cy2, toAllegroColor(cell.bgImage));

                    ALLEGRO_BITMAP* texture = getTextureFromData(cell.imageData, cell.imageSize);
                    if (texture) {
                        int bw = al_get_bitmap_width(texture);
                        int bh = al_get_bitmap_height(texture);
                        float scaleX = cellW / bw;
                        float scaleY = cellH / bh;
                        float angleRads = cell.imageAngle * (ALLEGRO_PI / 180.0f);
                        int flags = cell.imageFlipX ? ALLEGRO_FLIP_HORIZONTAL : 0;
                        al_draw_scaled_rotated_bitmap(texture, 
                            bw / 2.0f, bh / 2.0f, 
                            cx1 + cellW / 2.0f, cy1 + cellH / 2.0f, 
                            scaleX, scaleY, angleRads, flags);
                    }
                } 
                else {
                    Arcade::Color renderBg = cell.bg;
                    if (cell.c != ' ' && cell.bg.r == 0 && cell.bg.g == 0 && cell.bg.b == 0) {
                        renderBg = cell.fg; 
                    }
                    al_draw_filled_rectangle(cx1, cy1, cx2, cy2, toAllegroColor(renderBg));
                    if (cell.c != ' ' && cell.c != '\0') {
                        char str[2] = {cell.c, '\0'};
                        float textX = cx1 + (cellW / 2.0f);
                        float textY = cy1 + (cellH / 2.0f) - (al_get_font_line_height(_font) / 2.0f);
                        bool isSameColor = (renderBg.r == cell.fg.r && renderBg.g == cell.fg.g && renderBg.b == cell.fg.b);
                        Arcade::Color textCol = isSameColor ? Colors::Black : cell.fg;
                        al_draw_text(_font, toAllegroColor(textCol), textX, textY, ALLEGRO_ALIGN_CENTER, str);
                    }
                }
                if (cell.highlight) {
                    al_draw_filled_rectangle(cx1, cy1, cx2, cy2, al_map_rgba(255, 255, 255, 80));
                }
            }
        }
    }
}

void Allegro5Display::drawText(const std::string& text, float relativeX, float relativeY,
                               const Color& fg, const Color* bg, float scale) {
    if (!_font || text.empty())
        return;
    (void)scale;

    float screenX = relativeX * _width;
    float screenY = (relativeY * _height) - (al_get_font_line_height(_font) / 2.0f);

    if (bg) {
        int textWidth = al_get_text_width(_font, text.c_str());
        int textHeight = al_get_font_line_height(_font);
        al_draw_filled_rectangle(screenX - textWidth / 2.0f, screenY, 
                                 screenX + textWidth / 2.0f, screenY + textHeight, 
                                 toAllegroColor(*bg));
    }

    al_draw_text(_font, toAllegroColor(fg), screenX, screenY, ALLEGRO_ALIGN_CENTER, text.c_str());
}

void Allegro5Display::drawLine(char c, float x1, float x2, float y,
                               const Color& fg, const Color& bg, float scale) {
    (void)c;
    (void)bg;
    float startX = x1 * _width;
    float endX = x2 * _width;
    float screenY = y * _height;
    al_draw_line(startX, screenY, endX, screenY, toAllegroColor(fg), scale); 
}

void Allegro5Display::drawRect(float x1, float y1, float x2, float y2, const Color& color) {
    al_draw_filled_rectangle(x1 * _width, y1 * _height, x2 * _width, y2 * _height, toAllegroColor(color));
}

ALLEGRO_BITMAP* Allegro5Display::getTextureFromData(const unsigned char* data, unsigned int size) {
    if (_textureCache.find(data) != _textureCache.end()) {
        return _textureCache[data];
    }
    ALLEGRO_FILE* memfile = al_open_memfile((void*)data, size, "r");
    if (!memfile) return nullptr;
    ALLEGRO_BITMAP* bitmap = al_load_bitmap_f(memfile, ".png");
    al_fclose(memfile);

    if (bitmap)
        _textureCache[data] = bitmap;
    return bitmap;
}

void Allegro5Display::clearImageCache() {
    for (auto& pair : _textureCache) {
        al_destroy_bitmap(pair.second);
    }
    _textureCache.clear();
}

void Allegro5Display::playMusic(const unsigned char* data, unsigned int size, bool loop) {
    stopMusic();

    ALLEGRO_FILE* memfile = al_open_memfile((void*)data, size, "r");
    if (!memfile) return;

    _currentMusic = al_load_audio_stream_f(memfile, ".ogg", 4, 2048);

    if (_currentMusic) {
        al_set_audio_stream_playmode(_currentMusic, loop ? ALLEGRO_PLAYMODE_LOOP : ALLEGRO_PLAYMODE_ONCE);
        al_attach_audio_stream_to_mixer(_currentMusic, al_get_default_mixer());
    }
}

void Allegro5Display::playSound(const unsigned char* data, unsigned int size) {
    ALLEGRO_FILE* memfile = al_open_memfile((void*)data, size, "r");
    if (!memfile) return;

    ALLEGRO_SAMPLE* sample = al_load_sample_f(memfile, ".wav");
    al_fclose(memfile);

    if (sample) {
        al_play_sample(sample, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        _soundChunks.push_back(sample);
    }
}

void Allegro5Display::stopMusic() {
    if (_currentMusic) {
        al_destroy_audio_stream(_currentMusic);
        _currentMusic = nullptr;
    }
}

void Allegro5Display::setVolume(int percent) {
    float vol = static_cast<float>(percent) / 100.0f;
    ALLEGRO_MIXER* defaultMixer = al_get_default_mixer();
    if (defaultMixer) {
        al_set_mixer_gain(defaultMixer, vol);
    }
}

ALLEGRO_COLOR Allegro5Display::toAllegroColor(const Color& color) const {
    return al_map_rgba(color.r, color.g, color.b, color.a);
}

Key Allegro5Display::mapAllegroKeyToArcade(int keycode) {
    switch (keycode) {
        case ALLEGRO_KEY_UP:        return Key::UP;
        case ALLEGRO_KEY_DOWN:      return Key::DOWN;
        case ALLEGRO_KEY_LEFT:      return Key::LEFT;
        case ALLEGRO_KEY_RIGHT:     return Key::RIGHT;
        case ALLEGRO_KEY_ESCAPE:    return Key::ESCAPE;
        case ALLEGRO_KEY_ENTER:     return Key::ENTER;
        case ALLEGRO_KEY_SPACE:     return Key::SPACE;
        case ALLEGRO_KEY_BACKSPACE: return Key::BACKSPACE;
        case ALLEGRO_KEY_TAB:       return Key::TAB;
    }
    if (keycode >= ALLEGRO_KEY_A && keycode <= ALLEGRO_KEY_Z) {
        return static_cast<Key>(static_cast<int>(Key::A) + (keycode - ALLEGRO_KEY_A));
    }
    if (keycode >= ALLEGRO_KEY_0 && keycode <= ALLEGRO_KEY_9) {
        return static_cast<Key>(static_cast<int>(Key::NUM_0) + (keycode - ALLEGRO_KEY_0));
    }
    return Key::NONE;
}

}

extern "C" {
    Arcade::IDisplayModule* createDisplay() {
        return new Arcade::Allegro5Display();
    }

    void destroyDisplay(Arcade::IDisplayModule* display) {
        delete display;
    }
}