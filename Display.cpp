//
// Created by waylon on 5/20/26.
//
#include <iostream>
#include <ostream>

#include "Globals.h"

void drawGrid() {
    int cols = screenSize.x/gridSize.x;
    int rows = screenSize.y/gridSize.y;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Cell currentCell = grid[i][j];
            SDL_SetRenderDrawColor(renderer, currentCell.getColor().r, currentCell.getColor().g, currentCell.getColor().b, currentCell.getColor().a);
            SDL_FRect rect = currentCell.getRect();
            rect.x = j*gridSize.x;
            rect.y = i*gridSize.y;
            SDL_RenderFillRect(renderer, &rect);
        }
    }
}