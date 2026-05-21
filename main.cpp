#define SDL_MAIN_USE_CALLBACKS 1
#include "Globals.h"

//static SDL_Window *window;
//static SDL_Renderer *renderer;
std::vector<std::vector<Cell>> grid;
GridSize gridSize;
Screensize screenSize;
SDL_Window *window = nullptr;     // Actual allocation
SDL_Renderer *renderer = nullptr;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]){
    SDL_SetAppMetadata("Conway's Game of Life", "0.01","life");
    SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "8");
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return SDL_APP_FAILURE;
    }
    if (!SDL_CreateWindowAndRenderer("Conway's Game of Life",screenSize.x, screenSize.y, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, screenSize.x, screenSize.y, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    initGrid();
    return SDL_APP_CONTINUE;
}
//events
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppIterate(void *appstate) {
    SDL_RenderClear(renderer);
    updateGrid();
    drawGrid();
    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}