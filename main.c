#include <stdlib.h>
#include <time.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "constants.h"

#define BLOCK 40
#define WIDTH 10
#define HEIGHT 20
#define SHAPESIZE 4
#define SPAWNPOSX 3
#define SPAWNPOSY 20
#define SHAPECOUNT 7
#define COLORCOUNT 7
#define INTERVAL 300

int field[HEIGHT + SHAPESIZE][WIDTH];
bool shape[SHAPESIZE][SHAPESIZE];

void copy_shape(int shape_number, int orientation) {
    for (int i = 0; i < SHAPESIZE; i++) {
        for (int j = 0; j < SHAPESIZE; j++) {
            shape[i][j] = shapes[shape_number][orientation][SHAPESIZE - 1 - i][j];
        }
    }
}

bool check_shape_move(position shape_pos, direction shape_direction) {
    for (int i = 0; i < SHAPESIZE; i++) {
        for (int j = 0; j < SHAPESIZE; j++) {
            if (shape[i][j]) {
                position check_pos;
                check_pos.x = shape_pos.x + j, check_pos.y = shape_pos.y + i;

                switch (shape_direction) {
                    case DOWN:
                        check_pos.y--;
                        break;
                    case LEFT:
                        check_pos.x--;
                        break;
                    case RIGHT:
                        check_pos.x++;
                        break;
                }

                if (field[check_pos.y][check_pos.x] || check_pos.x < 0 || check_pos.x >= WIDTH || check_pos.y < 0) {
                    return false;
                }
            }
        }
    }

    return true;
}

bool check_shape_turn(int shape_number, int direction, position shape_pos) {
    for (int i = 0; i < SHAPESIZE; i++) {
        for (int j = 0; j < SHAPESIZE; j++) {
            if (shapes[shape_number][direction][i][j]) {
                if (shape_pos.x + j >= 0 && shape_pos.x + j < WIDTH) {
                    if (field[SHAPESIZE - 1 - (shape_pos.y + i)][shape_pos.x + j] != 0) {
                        return false;
                    }
                }
                else {
                    return false;
                }
            }
        }
    }

    return true;
}

int rotate_shape(int shape_number, int shape_direction, direction turn, position shape_pos) {
    int direction = shape_direction;

    if (turn == RIGHT) {
        direction++;
    }
    else {
        direction--;
    }

    if (direction == 4) {
        direction = 0;
    }
    else if (direction == -1) {
        direction = 3;
    }

    if (check_shape_turn(shape_number, direction, shape_pos)) {
        copy_shape(shape_number, direction);
        return direction;
    }

    return shape_direction;
}

bool check_field() {
    for (int i = 0; i < WIDTH; i++) {
        if (field[HEIGHT][i] != 0) {
            return false;
        }
    }

    bool full_lines[HEIGHT];

    bool full;

    for (int i = 0; i < HEIGHT; i++) {
        full = true;

        for (int j = 0; j < WIDTH; j++) {
            if (field[i][j] == 0) {
                full = false;
            }
        }

        if (full) {
            for (int j = i; j < HEIGHT; j++) {
                for (int k = 0; k < WIDTH; k++) {
                    field[j][k] = field[j + 1][k];
                }
            }

            i--;
        }
    }

    return true;
}

int main(int argc, char *argv[]) {
    int timer = 0, shape_color = 0, shape_direction = 0, shape_number = 0;
    position shape_pos;
    shape_pos.x = 0, shape_pos.y = 0;

    for (int i = 0; i < HEIGHT + SHAPESIZE; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = 0;
        }
    }

    srand(time(NULL));

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Mirsenors's Tetris", BLOCK * WIDTH, BLOCK * HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
    SDL_Event event;
    bool done = false, new_shape = true;

    SDL_FRect rect = {0, 0, BLOCK - 2, BLOCK - 2};

    while (!done) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
            else if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.key) {
                    case SDLK_LEFT:
                        if (check_shape_move(shape_pos, LEFT)) {
                            shape_pos.x--;
                        }
                        break;
                    case SDLK_RIGHT:
                        if (check_shape_move(shape_pos, RIGHT)) {
                            shape_pos.x++;
                        }
                        break;
                    case SDLK_DOWN:
                        if (check_shape_move(shape_pos, DOWN)) {
                            shape_pos.y--;
                        }
                        break;
                    case SDLK_SPACE:
                        while (true) {
                            if (check_shape_move(shape_pos, DOWN)) {
                                shape_pos.y--;
                            }
                            else {
                                break;
                            }
                        }
                        break;
                    case SDLK_UP:
                        shape_direction = rotate_shape(shape_number, shape_direction, RIGHT, shape_pos);
                        break;
                    case SDLK_D:
                        shape_direction = rotate_shape(shape_number, shape_direction, RIGHT, shape_pos);
                        break;
                    case SDLK_A:
                        shape_direction = rotate_shape(shape_number, shape_direction, LEFT, shape_pos);
                        break;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (SDL_GetTicks() / INTERVAL >= timer) {
            timer++;

            if (new_shape) {
                new_shape = false;
                shape_pos.x = SPAWNPOSX;
                shape_pos.y = SPAWNPOSY;
                shape_number = rand() % SHAPECOUNT;
                shape_direction = rand() % 4;
                shape_color = rand() % COLORCOUNT + 1;
                copy_shape(shape_number, shape_direction);
            }
            else {
                if (check_shape_move(shape_pos, DOWN)) {
                    shape_pos.y--;
                }
                else {
                    for (int i = 0; i < SHAPESIZE; i++) {
                        for (int j = 0; j < SHAPESIZE; j++) {
                            if (shape[i][j]) {
                                field[shape_pos.y + i][shape_pos.x + j] = shape_color;
                            }
                        }
                    }

                    if (check_field()) {
                        new_shape = true;
                        shape_pos.y = SPAWNPOSY;
                    }
                    else {
                        done = true;
                    }
                }
            }
        }

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                rect.x = j * BLOCK + 1;
                rect.y = (HEIGHT - 1 - i) * BLOCK + 1;
                SDL_Color tcolor = colors[field[i][j]];
                SDL_SetRenderDrawColor(renderer, tcolor.r, tcolor.g, tcolor.b, tcolor.a);
                SDL_RenderFillRect(renderer, &rect);
            }
        }

        for (int i = 0; i < SHAPESIZE; i++) {
            for (int j = 0; j < SHAPESIZE; j++) {
                if (shape[i][j]) {
                    rect.x = (j + shape_pos.x) * BLOCK + 1;
                    rect.y = (HEIGHT - 1 - (i + shape_pos.y)) * BLOCK + 1;
                    SDL_Color scolor = colors[shape_color];
                    SDL_SetRenderDrawColor(renderer, scolor.r, scolor.g, scolor.b, scolor.a);
                    SDL_RenderFillRect(renderer, &rect);
                }
            }
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}