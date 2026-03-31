/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** NCursesDisplay.hpp
*/

#pragma once
#include "IDisplayModule.hpp"
#include <ncurses.h>
#include <vector>

namespace Arcade {

class NCursesDisplay : public IDisplayModule {
public:
    NCursesDisplay();
    ~NCursesDisplay() override;

    void init(const std::string& title) override;
    void close() override;
    void clear() override;
    void display() override;
    bool isOpen() const override;

    std::string getTextInput() override;

    std::vector<Key> getKeys() override;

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

    std::string getName() const override { return "nCurses"; }

private:
    bool _isOpen;

    std::vector<MouseEvent> _mouseEvents;
    std::pair<float, float> _mousePos;
    bool _mouseMoved;
    int _lastGridX, _lastGridY;
    float _lastCellW, _lastCellH;
    int _lastGridW, _lastGridH;
    std::string _inputBuffer;

    void processMouseEvent();
    void calculateMouseGridPosition(MouseEvent& me, int mouseX, int mouseY);
    Key mapNcursesKeyToArcade(int ch);

    void initColors();
    short getColorPair(const Color& fg, const Color& bg);
    bool isSameColor(const Color& c1, const Color& c2) const;
    short rgbToNCursesColor(const Color& color) const;
};

}