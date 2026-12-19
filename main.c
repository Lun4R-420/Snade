#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL_keycode.h>
#include <time.h>

#define WIDTH 900
#define HEIGHT 600

#define CELL_SIZE 30
#define ROWS HEIGHT / CELL_SIZE
#define COLS WIDTH / CELL_SIZE

#define WHITE 0xFFFFFFFF
#define RED 0xFFFF0000

#define SNAKE(x, y) FillCell(surface, x, y, WHITE)
#define APPLE(x, y) FillCell(surface, x, y, RED)

int occupied[ROWS * COLS];

typedef struct Snake {
    int snake_x;
    int snake_y;
    struct Snake *next;
} Snake;

Snake *MoveSnake(Snake *snake, int x, int y, int eaten) {
    if (!eaten) {
        Snake *node = snake;
        occupied[node->snake_y * COLS + node->snake_x] = 0;
        snake = snake->next;
        free(node);
    }
    Snake *tmp = snake;
    while (tmp && tmp->next) {
        tmp = tmp->next;
    } 
    Snake *new_head = (Snake*)malloc(sizeof(Snake));
    if (new_head == NULL) {
        return NULL;
    }
    new_head->snake_x = x;
    new_head->snake_y = y;
    new_head->next = NULL;
    occupied[new_head->snake_y * COLS + new_head->snake_x] = 1;
    if (tmp == NULL) {
        return new_head;
    }
    tmp->next = new_head;
    return snake;
}

void DrawGrid(SDL_Surface *surface) {
    for (int x = 0; x < WIDTH; x += CELL_SIZE) {
        SDL_Rect rowRect = {x, 0, 1, HEIGHT};
        SDL_FillRect(surface, &rowRect, WHITE);
    }
    
    for (int y = 0; y < HEIGHT; y += CELL_SIZE) {
        SDL_Rect colRect = {0, y, WIDTH, 1};
        SDL_FillRect(surface, &colRect, WHITE);
    }
}

void FillCell(SDL_Surface *surface, int x, int y, uint32_t color) {
    SDL_Rect rect = {x * CELL_SIZE, y * CELL_SIZE, CELL_SIZE, CELL_SIZE};
    SDL_FillRect(surface, &rect, color);
}

void DrawSnake(SDL_Surface *surface, Snake *snake) {
    Snake *tmp = snake;
    while (tmp) {
        SNAKE(tmp->snake_x, tmp->snake_y);
        tmp = tmp->next;
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Snade", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Surface *surface = SDL_GetWindowSurface(window);
    
    int close = 0;

    srand(time(NULL));

    int snake_x = 5;
    int snake_y = 5;
    int apple_x = 15;
    int apple_y = 15;

    Snake *snake = (Snake*) malloc(sizeof(Snake));
    if (snake == NULL) {
        return 0;
    }

    snake->snake_x = snake_x;
    snake->snake_y = snake_y;
    snake->next = NULL;

    int eaten = 0;

    occupied[snake_x * snake_y] = 1;

    do {
        apple_x = rand() % COLS;
        apple_y = rand() % ROWS;
    } while (occupied[apple_y * COLS + apple_x]);

    while (!close) {
        eaten = 0;
        SDL_FillRect(surface, NULL, 0xFF000000);
        DrawSnake(surface, snake);
        APPLE(apple_x, apple_y);
        DrawGrid(surface);
        SDL_UpdateWindowSurface(window);

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                close = 1;
                break;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_UP) {
                    snake_y--;
                    if (snake_x == apple_x && snake_y == apple_y) {
                        eaten = 1;
                        do {
                            apple_x = rand() % COLS;
                            apple_y = rand() % ROWS;
                        } while (occupied[apple_y * COLS + apple_x]);
                    }
                    snake = MoveSnake(snake, snake_x, snake_y, eaten);
                }
                if (event.key.keysym.sym == SDLK_DOWN) {
                    snake_y++;
                    if (snake_x == apple_x && snake_y == apple_y) {
                        eaten = 1;
                        do {
                            apple_x = rand() % COLS;
                            apple_y = rand() % ROWS;
                        } while (occupied[apple_y * COLS + apple_x]);
                    }
                    snake = MoveSnake(snake, snake_x, snake_y, eaten);
                }
                if (event.key.keysym.sym == SDLK_LEFT) {
                    snake_x--;
                    if (snake_x == apple_x && snake_y == apple_y) {
                        eaten = 1;
                        do {
                            apple_x = rand() % COLS;
                            apple_y = rand() % ROWS;
                        } while (occupied[apple_y * COLS + apple_x]);
                    }
                    snake = MoveSnake(snake, snake_x, snake_y, eaten);
                }
                if (event.key.keysym.sym == SDLK_RIGHT) {
                    snake_x++;
                    if (snake_x == apple_x && snake_y == apple_y) {
                        eaten = 1;
                        do {
                            apple_x = rand() % COLS;
                            apple_y = rand() % ROWS;
                        } while (occupied[apple_y * COLS + apple_x]);
                    }
                    snake = MoveSnake(snake, snake_x, snake_y, eaten);
                }
            }
        }

        SDL_Delay(16);
    }

    while (snake) {
        Snake *node = snake->next;
        free(snake);
        snake = node;
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}