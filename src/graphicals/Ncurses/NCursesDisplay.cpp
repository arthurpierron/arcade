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

void NCursesDisplay::drawGrid(const std::vector<Cell>& cells, int gridWidth, int gridHeight, float x1, float y1, float x2, float y2,
                               int focusX, int focusY, const GridStyle& style) {
    (void)focusX; (void)focusY; (void)style;

    int termW = COLS;
    int termH = LINES;
    int areaWidth = static_cast<int>((x2 - x1) * termW);
    int areaHeight = static_cast<int>((y2 - y1) * termH);

    if (areaWidth <= 0 || areaHeight <= 0 || gridWidth <= 0 || gridHeight <= 0)
        return;
    int charWidth = areaWidth / gridWidth;
    int charHeight = areaHeight / gridHeight;
    if (charWidth > charHeight * 2) {
        charWidth = charHeight * 2;
    } else {
        charHeight = charWidth / 2;
    }
    if (charWidth < 2)
        charWidth = 2;
    if (charHeight < 1)
        charHeight = 1;

    int actualGridW = charWidth * gridWidth;
    int actualGridH = charHeight * gridHeight;
    int startX = static_cast<int>(x1 * termW) + (areaWidth - actualGridW) / 2;
    int startY = static_cast<int>(y1 * termH) + (areaHeight - actualGridH) / 2;

    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            int index = y * gridWidth + x;
            
            if (index < (int)cells.size()) {
                const Cell& cell = cells[index];
                char c = cell.c;
                if (c == '\0')
                    c = ' ';
                int screenX = startX + (x * charWidth);
                int screenY = startY + (y * charHeight);
                Arcade::Color renderFg = cell.fg;
                Arcade::Color renderBg = cell.bg;
                if (c != ' ' && rgbToNCursesColor(cell.bg) == COLOR_BLACK) {
                    renderBg = cell.fg;
                    renderFg = Colors::Black;
                }
                short pairId = getColorPair(renderFg, renderBg);
                chtype attr = COLOR_PAIR(pairId);
                if (cell.highlight)
                    attr |= A_STANDOUT;
                attron(attr);
                for (int sy = 0; sy < charHeight; ++sy) {
                    for (int sx = 0; sx < charWidth; ++sx) {
                        char drawChar = (sy == charHeight / 2 && sx == charWidth / 2) ? c : ' ';
                        mvaddch(screenY + sy, screenX + sx, drawChar);
                    }
                }

                attroff(attr);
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
    if (color.r > 150 && color.g > 50 && color.g < 200 && color.b < 50)
        return COLOR_YELLOW;
    struct NColor { short id; int r, g, b; };
    const NColor palette[8] = {
        { COLOR_BLACK,   0,   0,   0   },
        { COLOR_RED,     255, 0,   0   },
        { COLOR_GREEN,   0,   255, 0   },
        { COLOR_YELLOW,  255, 255, 0   },
        { COLOR_BLUE,    0,   0,   255 },
        { COLOR_MAGENTA, 255, 0,   255 },
        { COLOR_CYAN,    0,   255, 255 },
        { COLOR_WHITE,   255, 255, 255 }
    };

    short bestColor = COLOR_BLACK;
    int minDistance = 9999999; 

    for (int i = 0; i < 8; ++i) {
        int dr = color.r - palette[i].r;
        int dg = color.g - palette[i].g;
        int db = color.b - palette[i].b;
        
        int dist = (dr * dr) + (dg * dg) + (db * db);

        if (dist < minDistance) {
            minDistance = dist;
            bestColor = palette[i].id;
        }
    }
    if (bestColor == COLOR_BLACK && (color.r > 30 || color.g > 30 || color.b > 30))
        return COLOR_WHITE;
    return bestColor;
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