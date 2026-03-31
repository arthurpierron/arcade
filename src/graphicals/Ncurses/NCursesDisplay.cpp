/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** NCursesDisplay.cpp
*/

#include "NCursesDisplay.hpp"
#include <cmath>

namespace Arcade {

NCursesDisplay::NCursesDisplay() : _isOpen(false) {}

NCursesDisplay::~NCursesDisplay() {
    close();
}

void NCursesDisplay::init(const std::string& title) {
    (void)title;
    initscr();               
    noecho();
    cbreak();
    set_escdelay(25);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);         
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);

    if (has_colors()) {
        start_color();
        initColors();
    }
    _isOpen = true;
}

void NCursesDisplay::close() {
    if (_isOpen) {
        endwin();
        _isOpen = false;
    }
}

void NCursesDisplay::clear() {
    ::erase();
}

void NCursesDisplay::display() {
    ::refresh();
}

bool NCursesDisplay::isOpen() const {
    return _isOpen;
}

std::string NCursesDisplay::getTextInput() {
    std::string currentInput = _inputBuffer;
    _inputBuffer.clear();
    return currentInput;
}

std::vector<Key> NCursesDisplay::getKeys() {
    std::vector<Key> keys;
    _mouseEvents.clear();
    _mouseMoved = false;

    int ch;
    while ((ch = getch()) != ERR) {
        if (ch == KEY_MOUSE) {
            processMouseEvent();
        } else {
            if (std::isalnum(ch)) {
                _inputBuffer += static_cast<char>(ch);
            }
            Key mappedKey = mapNcursesKeyToArcade(ch);
            if (mappedKey != Key::NONE) {
                keys.push_back(mappedKey);
            }
        }
    }
    return keys;
}

void NCursesDisplay::processMouseEvent() {
    MEVENT event;
    if (getmouse(&event) != OK) {
        return;
    }
    MouseEvent me;
    me.relativeX = static_cast<float>(event.x) / COLS;
    me.relativeY = static_cast<float>(event.y) / LINES;
    
    _mousePos = {me.relativeX, me.relativeY};
    _mouseMoved = true;
    if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
        me.button = Key::MOUSE_LEFT;
    } else if (event.bstate & (BUTTON3_CLICKED | BUTTON3_PRESSED)) {
        me.button = Key::MOUSE_RIGHT;
    } else {
        me.button = Key::NONE;
    }
    calculateMouseGridPosition(me, event.x, event.y);
    _mouseEvents.push_back(me);
}

void NCursesDisplay::calculateMouseGridPosition(MouseEvent& me, int mouseX, int mouseY) {
    me.gridX = -1;
    me.gridY = -1;

    if (_lastCellW <= 0 || _lastCellH <= 0) {
        return;
    }
    int relX = mouseX - _lastGridX;
    int relY = mouseY - _lastGridY;
    if (relX >= 0 && relX < (_lastCellW * _lastGridW) &&
        relY >= 0 && relY < (_lastCellH * _lastGridH)) {
        
        me.gridX = static_cast<int>(relX / _lastCellW);
        me.gridY = static_cast<int>(relY / _lastCellH);
    }
}

Key NCursesDisplay::mapNcursesKeyToArcade(int ch) {
    switch (ch) {
        case KEY_UP:
            return Key::UP;
        case KEY_DOWN:
            return Key::DOWN;
        case KEY_LEFT:
            return Key::LEFT;
        case KEY_RIGHT:
            return Key::RIGHT;
        case 27:
            return Key::ESCAPE;
        case '\n':
            return Key::ENTER;
        case ' ':
            return Key::SPACE;
        case '\t':
            return Key::TAB;
        case KEY_BACKSPACE: 
        case 127:
            return Key::BACKSPACE;
    }
    int upperCh = std::toupper(ch);
    if (upperCh >= 'A' && upperCh <= 'Z') {
        return static_cast<Key>(static_cast<int>(Key::A) + (upperCh - 'A'));
    }
    if (ch >= '0' && ch <= '9') {
        return static_cast<Key>(static_cast<int>(Key::NUM_0) + (ch - '0'));
    }
    return Key::NONE;
}

std::vector<MouseEvent> NCursesDisplay::getMouseEvents() {return _mouseEvents;}

std::pair<float, float> NCursesDisplay::getMousePosition() const {return _mousePos;}

bool NCursesDisplay::hasMouseMoved() const {return _mouseMoved;}

void NCursesDisplay::drawGrid(const std::vector<Cell>& cells, int gridWidth, int gridHeight,
                              float x1, float y1, float x2, float y2,
                              int focusX, int focusY, const GridStyle& style) {
    (void)focusX; (void)focusY; (void)style;
    
    int startX = static_cast<int>(x1 * COLS);
    int startY = static_cast<int>(y1 * LINES);
    int endX = static_cast<int>(x2 * COLS);
    int endY = static_cast<int>(y2 * LINES);
    
    int drawWidth = endX - startX;
    int drawHeight = endY - startY;

    _lastGridX = startX;
    _lastGridY = startY;
    _lastGridW = gridWidth;
    _lastGridH = gridHeight;
    _lastCellW = (gridWidth > 0) ? (static_cast<float>(drawWidth) / gridWidth) : 0;
    _lastCellH = (gridHeight > 0) ? (static_cast<float>(drawHeight) / gridHeight) : 0;

    if (drawWidth > 0 && drawHeight > 0 && gridWidth > 0 && gridHeight > 0) {
        float cellW = static_cast<float>(drawWidth) / gridWidth;
        float cellH = static_cast<float>(drawHeight) / gridHeight;

        for (int y = 0; y < gridHeight; ++y) {
            for (int x = 0; x < gridWidth; ++x) {
                int index = y * gridWidth + x;
                if (index < (int)cells.size()) {
                    char c = cells[index].c;
                    if (c == '\0') c = ' ';
                    
                    int screenX = startX + static_cast<int>(x * cellW);
                    int screenY = startY + static_cast<int>(y * cellH);
                    
                    short pairId = getColorPair(cells[index].fg, cells[index].bg);
                    attron(COLOR_PAIR(pairId));
                    
                    mvaddch(screenY, screenX, c);
                    
                    attroff(COLOR_PAIR(pairId));
                }
            }
        }
    }
}

void NCursesDisplay::drawText(const std::string& text, float relativeX, float relativeY,
                              const Color& fg, const Color* bg, float scale) {
    (void)scale;
    Color backgroundColor = (bg != nullptr) ? *bg : Colors::Black;

    short pairId = getColorPair(fg, backgroundColor);
    int screenX = static_cast<int>(relativeX * COLS) - (text.length() / 2);
    int screenY = static_cast<int>(relativeY * LINES);
    
    attron(COLOR_PAIR(pairId));
    mvprintw(screenY, screenX, "%s", text.c_str());
    attroff(COLOR_PAIR(pairId));
}

void NCursesDisplay::drawLine(char c, float x1, float x2, float y,
                              const Color& fg, const Color& bg, float scale) {
    (void)scale;
    int startX = static_cast<int>(x1 * COLS);
    int endX = static_cast<int>(x2 * COLS);
    int screenY = static_cast<int>(y * LINES);

    short pairId = getColorPair(fg, bg);
    attron(COLOR_PAIR(pairId));

    for (int i = startX; i <= endX; ++i) {
        mvaddch(screenY, i, c);
    }

    attroff(COLOR_PAIR(pairId));
}

void NCursesDisplay::initColors() {
    int pair_id = 1;
    for (short bg = COLOR_BLACK; bg <= COLOR_WHITE; ++bg) {
        for (short fg = COLOR_BLACK; fg <= COLOR_WHITE; ++fg) {
            init_pair(pair_id, fg, bg);
            pair_id++;
        }
    }
}

short NCursesDisplay::getColorPair(const Arcade::Color& fg, const Arcade::Color& bg) {
    short ncurses_fg = rgbToNCursesColor(fg);
    short ncurses_bg = rgbToNCursesColor(bg);

    return 1 + (ncurses_bg * 8) + ncurses_fg;
}

bool NCursesDisplay::isSameColor(const Arcade::Color& c1, const Arcade::Color& c2) const {
    return c1.r == c2.r && c1.g == c2.g && c1.b == c2.b;
}

short NCursesDisplay::rgbToNCursesColor(const Arcade::Color& color) const {
    using namespace Arcade::Colors;

    if (isSameColor(color, Red)   || isSameColor(color, DarkRed))
        return COLOR_RED;
    if (isSameColor(color, Green) || isSameColor(color, DarkGreen))
        return COLOR_GREEN;
    if (isSameColor(color, Blue)  || isSameColor(color, LightBlue))
        return COLOR_BLUE;
    if (isSameColor(color, Yellow)|| isSameColor(color, Orange))
        return COLOR_YELLOW;
    if (isSameColor(color, Cyan))
        return COLOR_CYAN;
    if (isSameColor(color, Magenta))
        return COLOR_MAGENTA;
    if (isSameColor(color, White))
        return COLOR_WHITE;
    if (isSameColor(color, Black) || isSameColor(color, DarkGray) || isSameColor(color, Gray))
        return COLOR_BLACK;

    if (color.r > 128 && color.g < 128 && color.b < 128)
        return COLOR_RED;
    if (color.r < 128 && color.g > 128 && color.b < 128)
        return COLOR_GREEN;
    if (color.r < 128 && color.g < 128 && color.b > 128)
        return COLOR_BLUE;
    return COLOR_WHITE;
}

}

extern "C" {
    Arcade::IDisplayModule* createDisplay() {
        return new Arcade::NCursesDisplay();
    }

    void destroyDisplay(Arcade::IDisplayModule* display) {
        delete display;
    }
}