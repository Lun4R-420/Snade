#include <stdio.h>
#include <SDL2/SDL.h>

#define width 900
#define height 600

#define cell_size 30
#define rows height / cell_size
#define cols width / cell_size

#define white 0xFFFFFFFF

void DrawGrid(SDL_Surface *surface) {
    for (int x = 0; x < width; x += cell_size) {
        SDL_Rect rowRect = {x, 0, 1, height};
        SDL_FillRect(surface, &rowRect, white);
    }
    
    for (int y = 0; y < height; y += cell_size) {
        SDL_Rect colRect = {0, y, width, 1};
        SDL_FillRect(surface, &colRect, white);
    }
}

void FillCell(SDL_Surface *surface, int x, int y, uint32_t color) {
    SDL_Rect rect = {x * cell_size, y * cell_size, cell_size, cell_size};
    SDL_FillRect(surface, &rect, color);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Snade", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
    SDL_Surface *surface = SDL_GetWindowSurface(window);
    
    int close = 0;

    while (!close) {
        FillCell(surface, 9, 6, white);
        DrawGrid(surface);
        SDL_UpdateWindowSurface(window);

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                close = 1;
                break;
            }
        }

        SDL_Delay(16);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}