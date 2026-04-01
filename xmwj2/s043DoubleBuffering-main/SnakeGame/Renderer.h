#pragma once

#include "Common.h"

#include <string>
#include <vector>
#include <windows.h>

class Renderer {
public:
    Renderer(int boardWidth, int boardHeight);
    ~Renderer();

    bool Initialize();
    void BeginFrame();
    void DrawBorder();
    void DrawSnake(const std::vector<Point>& body);
    void DrawFood(const Point& food);
    void DrawText(int row, const std::string& text);
    void Present();

private:
    void HideCursor(HANDLE h) const;

    int boardWidth_;
    int boardHeight_;
    int renderWidth_;
    int renderHeight_;

    HANDLE bufferA_{INVALID_HANDLE_VALUE};
    HANDLE bufferB_{INVALID_HANDLE_VALUE};
    bool useBufferA_{true};
    std::vector<std::string> screen_;
};
