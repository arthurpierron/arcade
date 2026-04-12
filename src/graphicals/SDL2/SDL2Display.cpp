/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** SDL2Display.cpp
*/

#include "SDL2Display.hpp"
#include <iostream>

namespace Arcade {

SDL2Display::SDL2Display() : _isOpen(false), _width(1280), _height(720),
                             _window(nullptr), _renderer(nullptr), _font(nullptr),
                             _currentMusic(nullptr), 
                             _lastGridStartX(0.0f), _lastGridStartY(0.0f), 
                             _lastGridCellW(0.0f), _lastGridCellH(0.0f),
                             _lastGridCols(0), _lastGridRows(0) {}

SDL2Display::~SDL2Display() {
    close();
}

void SDL2Display::init(const std::string& title) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "Erreur SDL_Init : " << SDL_GetError() << std::endl;
        return;
    }
    if (TTF_Init() == -1) {
        std::cerr << "Erreur TTF_Init : " << TTF_GetError() << std::endl;
        return;
    }
    _window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _width, _height, SDL_WINDOW_SHOWN);
    if (!_window)
        return;
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_SetRenderDrawBlendMode(_renderer, SDL_BLENDMODE_BLEND);
    _font = TTF_OpenFont("assets/police.otf", 24);
    if (!_font)
        std::cerr << "impossible de charger la font" << std::endl;
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
        std::cerr << "Erreur Mix_OpenAudio : " << Mix_GetError() << std::endl;
    int imgFlags = IMG_INIT_PNG;
    if (!(IMG_Init(imgFlags) & imgFlags)) {
        std::cerr << "Erreur SDL_image : " << IMG_GetError() << std::endl;
    }
    SDL_StartTextInput();
    _isOpen = true;
}

void SDL2Display::close() {
    if (_isOpen) {
        SDL_StopTextInput();
        Mix_HaltMusic();
        Mix_HaltChannel(-1);
        clearImageCache();
        
        if (_font) {
            TTF_CloseFont(_font);
            _font = nullptr;
        }
        if (_renderer) {
            SDL_DestroyRenderer(_renderer);
            _renderer = nullptr;
        }
        if (_window) {
            SDL_DestroyWindow(_window);
            _window = nullptr;
        }
        if (_currentMusic) {
            Mix_FreeMusic(_currentMusic);
            _currentMusic = nullptr;
        }
        Mix_CloseAudio();
        Mix_Quit();
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        _isOpen = false;
    }
}

void SDL2Display::clear() {
    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
    SDL_RenderClear(_renderer);
}

void SDL2Display::display() {
    SDL_RenderPresent(_renderer);
}

bool SDL2Display::isOpen() const {
    return _isOpen;
}

std::vector<Key> SDL2Display::getKeys() {
    std::vector<Key> keys;
    SDL_Event event;

    _mouseEvents.clear();
    _mouseMoved = false;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            _isOpen = false;
        } else if (event.type == SDL_KEYDOWN) {
            handleKeyDown(event, keys);
        } else if (event.type == SDL_TEXTINPUT) {
            handleTextInput(event);
        } else if (event.type == SDL_MOUSEMOTION) {
            handleMouseMotion(event);
        } else if (event.type == SDL_MOUSEBUTTONDOWN) {
            handleMouseButtonDown(event);
        }
    }
    return keys;
}

void SDL2Display::handleKeyDown(const SDL_Event& event, std::vector<Key>& keys) {
    Key mappedKey = mapSdlKeyToArcade(event.key.keysym.sym);
    if (mappedKey != Key::NONE) {
        keys.push_back(mappedKey);
    }
}

void SDL2Display::handleTextInput(const SDL_Event& event) {
    _inputBuffer += event.text.text;
}

void SDL2Display::handleMouseMotion(const SDL_Event& event) {
    _mousePos.first = static_cast<float>(event.motion.x) / _width;
    _mousePos.second = static_cast<float>(event.motion.y) / _height;
    _mouseMoved = true;

    Arcade::MouseEvent mEvent;
    mEvent.relativeX = _mousePos.first;
    mEvent.relativeY = _mousePos.second;
    mEvent.button = Arcade::Key::NONE;
    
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

void SDL2Display::handleMouseButtonDown(const SDL_Event& event) {
    MouseEvent mEvent;
    
    mEvent.relativeX = static_cast<float>(event.button.x) / _width;
    mEvent.relativeY = static_cast<float>(event.button.y) / _height;

    if (event.button.button == SDL_BUTTON_LEFT) {
        mEvent.button = Key::MOUSE_LEFT;
    } else if (event.button.button == SDL_BUTTON_RIGHT) {
        mEvent.button = Key::MOUSE_RIGHT;
    } else if (event.button.button == SDL_BUTTON_MIDDLE) {
        mEvent.button = Key::MOUSE_MIDDLE;
    } else {
        mEvent.button = Key::NONE;
    }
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

std::string SDL2Display::getTextInput() {
    std::string tmp = _inputBuffer;
    _inputBuffer.clear();
    return tmp;
}

void SDL2Display::drawRect(float x1, float y1, float x2, float y2, const Color& color) {
    SDL_Rect rect;
    rect.x = static_cast<int>(x1 * _width);
    rect.y = static_cast<int>(y1 * _height);
    rect.w = static_cast<int>((x2 - x1) * _width);
    rect.h = static_cast<int>((y2 - y1) * _height);

    SDL_SetRenderDrawColor(_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(_renderer, &rect);
}

void SDL2Display::drawGrid(const std::vector<Cell>& cells, int gridWidth, int gridHeight,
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

    float cellW = static_cast<float>(drawWidth) / gridWidth;
    float cellH = static_cast<float>(drawHeight) / gridHeight;

    if (gridWidth > 0 && gridHeight > 0) {
        _lastGridCols = gridWidth;
        _lastGridRows = gridHeight;
        _lastGridStartX = x1;
        _lastGridStartY = y1;
        _lastGridCellW = (x2 - x1) / gridWidth;
        _lastGridCellH = (y2 - y1) / gridHeight;
    }

    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            int index = y * gridWidth + x;
            if (index < (int)cells.size()) {
                const Cell& cell = cells[index];
                
                SDL_Rect rect;
                rect.x = startX + static_cast<int>(x * cellW);
                rect.y = startY + static_cast<int>(y * cellH);
                rect.w = static_cast<int>((x + 1) * cellW) - static_cast<int>(x * cellW);
                rect.h = static_cast<int>((y + 1) * cellH) - static_cast<int>(y * cellH);
                if (cell.imageData != nullptr && cell.imageSize > 0) {
                    SDL_SetRenderDrawColor(_renderer, cell.bgImage.r, cell.bgImage.g, cell.bgImage.b, cell.bgImage.a);
                    SDL_RenderFillRect(_renderer, &rect);
                    SDL_Texture* texture = getTextureFromData(cell.imageData, cell.imageSize);
                    
                    if (texture) {
                        SDL_RendererFlip flip = cell.imageFlipX ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
                        SDL_RenderCopyEx(_renderer, texture, nullptr, &rect, cell.imageAngle, nullptr, flip);
                    }
} 
            else {
                Arcade::Color renderBg = cell.bg;
                if (cell.c != ' ' && cell.bg.r == 0 && cell.bg.g == 0 && cell.bg.b == 0) {
                    renderBg = cell.fg;
                }

                SDL_SetRenderDrawColor(_renderer, renderBg.r, renderBg.g, renderBg.b, renderBg.a);
                SDL_RenderFillRect(_renderer, &rect);
                if (cell.c != ' ' && cell.c != '\0') {
                    char str[2] = {cell.c, '\0'};
                    bool isSameColor = (renderBg.r == cell.fg.r && renderBg.g == cell.fg.g && renderBg.b == cell.fg.b);
                    Arcade::Color textCol = isSameColor ? Colors::Black : cell.fg;
                    SDL_Color sdlColor = {textCol.r, textCol.g, textCol.b, textCol.a};
                    if (_font) {
                        SDL_Surface* surface = TTF_RenderText_Solid(_font, str, sdlColor);
                        if (surface) {
                            SDL_Texture* texture = SDL_CreateTextureFromSurface(_renderer, surface);
                            SDL_Rect textRect;
                            textRect.w = surface->w;
                            textRect.h = surface->h;
                            textRect.x = rect.x + (rect.w - textRect.w) / 2;
                            textRect.y = rect.y + (rect.h - textRect.h) / 2;
                            SDL_RenderCopy(_renderer, texture, nullptr, &textRect);
                            SDL_DestroyTexture(texture);
                            SDL_FreeSurface(surface);
                        }
                    }
                }
            }
                if (cell.highlight) {
                    SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 80);
                    SDL_RenderFillRect(_renderer, &rect);
                }
            }
        }
    }
}

void SDL2Display::drawText(const std::string& text, float relativeX, float relativeY,
                           const Color& fg, const Color* bg, float scale) {
    if (!_font || text.empty())
        return;
    (void)scale; 
    SDL_Color textColor = toSdlColor(fg);
    SDL_Surface* surface = nullptr;
    if (bg) {
        surface = TTF_RenderUTF8_Shaded(_font, text.c_str(), textColor, toSdlColor(*bg));
    } else {
        surface = TTF_RenderUTF8_Blended(_font, text.c_str(), textColor);
    }
    if (!surface)
        return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(_renderer, surface);
    SDL_Rect destRect;
    destRect.w = surface->w;
    destRect.h = surface->h;
    destRect.x = static_cast<int>(relativeX * _width) - (destRect.w / 2);
    destRect.y = static_cast<int>(relativeY * _height) - (destRect.h / 2);
    SDL_RenderCopy(_renderer, texture, nullptr, &destRect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void SDL2Display::drawLine(char c, float x1, float x2, float y,
                           const Color& fg, const Color& bg, float scale) {
    (void)c;
    (void)bg;
    (void)scale;
    int startX = static_cast<int>(x1 * _width);
    int endX = static_cast<int>(x2 * _width);
    int screenY = static_cast<int>(y * _height);

    SDL_SetRenderDrawColor(_renderer, fg.r, fg.g, fg.b, fg.a);
    SDL_RenderDrawLine(_renderer, startX, screenY, endX, screenY);
}

SDL_Color SDL2Display::toSdlColor(const Color& color) const {
    return {color.r, color.g, color.b, color.a};
}

Key SDL2Display::mapSdlKeyToArcade(SDL_Keycode keycode) {
    switch (keycode) {
        case SDLK_UP:
            return Key::UP;
        case SDLK_DOWN:
            return Key::DOWN;
        case SDLK_LEFT:
            return Key::LEFT;
        case SDLK_RIGHT:
            return Key::RIGHT;
        case SDLK_ESCAPE:
            return Key::ESCAPE;
        case SDLK_RETURN:
            return Key::ENTER;
        case SDLK_SPACE:
            return Key::SPACE;
        case SDLK_BACKSPACE:
            return Key::BACKSPACE;
        case SDLK_TAB:
            return Key::TAB;
        case SDLK_n:
            return Key::N;
        case SDLK_g:
            return Key::G;
        case SDLK_r:
            return Key::R;
        default:
            return Key::NONE;
    }
}

void SDL2Display::playMusic(const unsigned char* data, unsigned int size, bool loop) {
    if (_currentMusic) {
        Mix_FreeMusic(_currentMusic);
        _currentMusic = nullptr;
    }
    SDL_RWops* rw = SDL_RWFromConstMem(data, size);
    if (!rw)
        return;
    _currentMusic = Mix_LoadMUS_RW(rw, 1); 
    if (_currentMusic) {
        Mix_PlayMusic(_currentMusic, loop ? -1 : 1);
    }
}

void SDL2Display::playSound(const unsigned char* data, unsigned int size) {
    SDL_RWops* rw = SDL_RWFromConstMem(data, size);
    if (!rw) return;

    Mix_Chunk* chunk = Mix_LoadWAV_RW(rw, 1);
    if (chunk) {
        Mix_PlayChannel(-1, chunk, 0);
        _soundChunks.push_back(chunk);
    }
}

void SDL2Display::stopMusic() {
    Mix_HaltMusic();
}

void SDL2Display::setVolume(int percent) {
    int volume = (percent * MIX_MAX_VOLUME) / 100;
    Mix_VolumeMusic(volume);
    Mix_Volume(-1, volume);
}

std::vector<MouseEvent> SDL2Display::getMouseEvents() {
    return _mouseEvents;
}

std::pair<float, float> SDL2Display::getMousePosition() const {
    return _mousePos;
}

bool SDL2Display::hasMouseMoved() const {
    return _mouseMoved;
}

SDL_Texture* SDL2Display::getTextureFromData(const unsigned char* data, unsigned int size) {
    if (_textureCache.find(data) != _textureCache.end()) {
        return _textureCache[data];
    }
    SDL_RWops* rw = SDL_RWFromConstMem(data, size);
    if (!rw)
        return nullptr;
    SDL_Surface* surface = IMG_Load_RW(rw, 1);
    if (!surface)
        return nullptr;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(_renderer, surface);
    SDL_FreeSurface(surface);
    _textureCache[data] = texture;
    return texture;
}

void SDL2Display::clearImageCache() {
    for (auto chunk : _soundChunks) {
        Mix_FreeChunk(chunk);
    }
    _soundChunks.clear();
    for (auto& pair : _textureCache) {
        SDL_DestroyTexture(pair.second);
    }
    _textureCache.clear();
}

}

extern "C" {
    Arcade::IDisplayModule* createDisplay() {
        return new Arcade::SDL2Display();
    }

    void destroyDisplay(Arcade::IDisplayModule* display) {
        delete display;
    }
}