#include <iostream>

#include "Globals.h"
//
// Created by waylon on 5/20/26.
//

void initGrid() {
    grid.clear();
    bool flip = false;
    int cols = screenSize.x/gridSize.x;
    int rows = screenSize.y/gridSize.y;
    RGBA colorwhite;
    RGBA colorBlack;
    colorwhite.r = 255;
    colorwhite.g = 255;
    colorwhite.b = 255;
    colorwhite.a = 255;

    for (int i = 0; i < rows; i++) {
        std::vector<Cell> row;
        for (int j = 0; j < cols; j++) {
            Cell cell(gridSize);
            cell.setAlive(SDL_rand(2));
            if (cell.isCellAlive() == true) {
                cell.setColor(colorwhite);
            }
            if (cell.isCellAlive() == false) {
                cell.setColor(colorBlack);
            }
            row.push_back(cell);
        }
        grid.push_back(row);
    }
}
void updateGrid() {
    std::vector<std::vector<Cell>> newGrid;

        for (int row =0; row < grid.size(); row++) {
            std::vector<Cell> newRow;
            for (int col = 0; col < grid[row].size(); col++) {
                Cell currentCell = grid[row][col];
                int aliveNeighbours = 0;

                for (int yOffset = -1; yOffset <= 1; yOffset++) {
                    for (int xOffset = -1; xOffset <= 1; xOffset++) {
                        if (yOffset == 0 && xOffset == 0) {
                            continue;
                        }
                        int neighborY = row+yOffset;
                        int neighborX = col+xOffset;

                        if (neighborY >= 0 && neighborY < grid.size() &&
                            neighborX >= 0 && neighborX < grid[neighborY].size()) {

                            if (grid[neighborY][neighborX].isCellAlive()) {
                                aliveNeighbours++;
                            }
                            }

                    }
                }
                if (currentCell.isCellAlive()) {
                    if (aliveNeighbours < 2 || aliveNeighbours > 3) {
                        currentCell.setAlive(false);
                    }
                } else {
                    if (aliveNeighbours == 3) {
                        currentCell.setAlive(true);
                    }
                }
                std::cout << aliveNeighbours << std::endl;
                currentCell.updateCell();
                newRow.push_back(currentCell);
            }
            newGrid.push_back(newRow);
        }

    grid.clear();
    grid = newGrid;
}

void Cell::updateCell() {
    if (this->isAlive == true && this->color.g == 255) {
        if (this->color.r  >=0) {
            this->color.r -= 10;
        }
        if (this->color.b  >=0) {
            this->color.b -= 10;
        }
        if (this->color.b < 0 || this->color.r < 0) {
            this->color.r = 0;
            this->color.b = 0;
        }
        return;
    }
    if(this->isAlive == true) {
        this->color = aliveColor;
    };
    if (!this->isAlive && this->color.g == 0) {
        if (this->color.r >= 0){this->color.r -= 50;}
        if (this->color.r <= 0){this->color.r = 0;}
        return;
    }
    if(this->isAlive == false) {
        this->color = deathColor;
    }
}