#include "cglm/struct/vec2.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL_image.h>
#include <SDL_render.h>
#include <SDL_timer.h>
#include <cglm/types-struct.h>

#define ASSERT(_e, ...)               \
    if (!(_e)) {                      \
        fprintf(stderr, __VA_ARGS__); \
        exit(1);                      \
    }

#define SCR_WIDTH 800
#define SCR_HEIGHT 600
#define LOGICAL_WIDTH 1000
#define LOGICAL_HEIGHT 1000

typedef struct State {
    bool          quit;
    SDL_Window   *window;
    SDL_Renderer *renderer;
} State;

typedef struct Entity {
    SDL_Texture *texture;
    vec2s        pos;
    float        vel, width, height;
    double       lastPerf;
} Entity;

State state = {
    .quit = false,
    .window = NULL,
    .renderer = NULL,
};
Entity entity = {
    .texture = NULL,
    .pos = {
        .x = LOGICAL_WIDTH / 2.0f,
        .y = LOGICAL_HEIGHT / 2.0f,
    },
    .vel = 300.0f,
    .width = 100.0f,
    .height = 100.0f,
    .lastPerf = 0.0,
};

static inline void
initSDL();

static inline void
loadTextures();

static inline void
handleInput(double dT);

static inline void
render();

static inline void
closeSDL();

int
main(int argc, char *argv[]) {
    initSDL();
    loadTextures();

    const double perfFreq = SDL_GetPerformanceFrequency();
    Uint64       totalFramePerf = 0;
    Uint32       totalFrames = 0;
    while (!state.quit) {
        ++totalFrames;
        Uint64 startPerf = SDL_GetPerformanceCounter();
        double deltaPerf = (startPerf - entity.lastPerf) / perfFreq;

        handleInput(deltaPerf);
        entity.lastPerf = startPerf;
        render();

        Uint64 endPerf = SDL_GetPerformanceCounter();
        totalFramePerf += endPerf - startPerf;
        printf("FPS: %f\n", 1 / ((endPerf - startPerf) / perfFreq));
        printf("Avg FPS: %f\n\n", perfFreq / (totalFramePerf / (double)totalFrames));
    }

    closeSDL();
    return 0;
}

static inline void
initSDL() {
    ASSERT(!SDL_Init(SDL_INIT_VIDEO), "SDL_Init Error: %s\n", SDL_GetError())

    state.window = SDL_CreateWindow(
        "Game",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        SCR_WIDTH,
        SCR_HEIGHT,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (state.window == NULL) {
        fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }

    state.renderer = SDL_CreateRenderer(state.window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!state.renderer) {
        SDL_DestroyWindow(state.window);
        state.window = NULL;
        fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }
    SDL_RenderSetLogicalSize(state.renderer, LOGICAL_WIDTH, LOGICAL_HEIGHT);
    SDL_SetRenderDrawBlendMode(state.renderer, SDL_BLENDMODE_BLEND);

    ASSERT(IMG_Init(IMG_INIT_PNG), "SDL_image Error: %s\n", IMG_GetError());
}

static inline void
loadTextures() {
    entity.texture = IMG_LoadTexture(state.renderer, RESOURCES_PATH "amogus.png");
    ASSERT(entity.texture, "IMG_LoadTexture Error: %s\n", IMG_GetError());
}

static inline void
handleInput(double dT) {
    float velocity = entity.vel * dT;
    vec2s movement = {0.0f, 0.0f};

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
            case SDL_QUIT:
                state.quit = true;
            case SDL_KEYDOWN:
                switch (ev.key.keysym.sym) {
                    case SDLK_w:
                        printf("1\n");
                        movement = glms_vec2_add((vec2s){0.0f, -1.0f}, movement);
                        break;
                    case SDLK_a:
                        movement = glms_vec2_add((vec2s){-1.0f, 0.0f}, movement);
                        break;
                    case SDLK_d:
                        movement = glms_vec2_add((vec2s){1.0f, 0.0f}, movement);
                        break;
                    case SDLK_s:
                        movement = glms_vec2_add((vec2s){0.0f, 1.0f}, movement);
                        break;
                }
        }
        break;
    }

    movement = glms_vec2_normalize(movement);
    movement = glms_vec2_scale(movement, velocity);
    entity.pos = glms_vec2_add(entity.pos, movement);
    printf("pos %f %f \n", entity.pos.x, entity.pos.y);
}

static inline void
render() {
    SDL_SetRenderDrawColor(state.renderer, 70, 70, 70, 255);
    SDL_RenderClear(state.renderer);

    SDL_FRect square = {
        .x = entity.pos.x - entity.width / 2,
        .y = entity.pos.y - entity.height / 2,
        .w = entity.width,
        .h = entity.height,
    };
    SDL_SetRenderDrawColor(state.renderer, 0, 0, 0, 0);
    SDL_RenderFillRectF(state.renderer, &square);
    SDL_RenderCopyF(state.renderer, entity.texture, NULL, &square);

    SDL_RenderPresent(state.renderer);
}

static inline void
closeSDL() {
    SDL_DestroyRenderer(state.renderer);
    state.renderer = NULL;
    SDL_DestroyWindow(state.window);
    state.window = NULL;
    IMG_Quit();
    SDL_Quit();
}
