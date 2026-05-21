//
// Created by waylon on 5/20/26.
//

#ifndef CONWAYSGAMEOFSDL3_GLOBALS_H
#define CONWAYSGAMEOFSDL3_GLOBALS_H

#endif //CONWAYSGAMEOFSDL3_GLOBALS_H
#include <vector>
#include "SDL3/SDL.h"
#include <SDL3/SDL_main.h>

struct Screensize {
    const int x {900};
    const int y {900};
};
struct GridSize {
    const int x {50};
    const int y {50};
};

struct RGBA {
     int r {0}, g {0}, b {0}, a {255};
};

class Cell {
    private:
        bool isAlive{true};
        RGBA color;
        RGBA aliveColor{255,255,255,255};
        RGBA deathColor{255,0,0,255};
        SDL_FRect rect;
    public:
    Cell(GridSize gridSize){this->rect.w = gridSize.x, this->rect.h = gridSize.y;}
    SDL_FRect getRect(){return this->rect;}
    RGBA getColor(){return color;}
    void setColor(RGBA color){this->color = color;}
    bool isCellAlive(){return this->isAlive;}
    void setAlive(bool alive){this->isAlive = alive;}
    void updateCell();
};

extern std::vector<std::vector<Cell>> grid;
extern GridSize gridSize;
extern Screensize screenSize;
extern SDL_Window *window;
extern SDL_Renderer *renderer;


void drawGrid();
void initGrid();
void updateGrid();
