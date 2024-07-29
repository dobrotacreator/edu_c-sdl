#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL_image.h>

#define ASSERT(_e, ...)               \
    if (!(_e)) {                      \
        fprintf(stderr, __VA_ARGS__); \
        exit(1);                      \
    }

#define SCR_WIDTH 800
#define SCR_HEIGHT 600
#define ASPECT_RATIO 1.333333333f

typedef struct State {
    bool          quit;
    SDL_Window   *window;
    SDL_Renderer *renderer;
} State;

typedef struct Entity {
    SDL_Texture *texture;
    SDL_Rect     repr;
    float        speed;
} Entity;

State state = {
        .quit = false,
        .window = NULL,
        .renderer = NULL,
};
bool needResize = false;

static inline void
initSDL();

static inline void
handleInput();

static inline void
handleWinResize();

static inline void
closeSDL();

int
main(int argc, char *argv[]) {
    initSDL();

    SDL_Texture *gTexture = NULL;
    gTexture = IMG_LoadTexture(state.renderer, RESOURCES_PATH "amogus.png");
    ASSERT(gTexture != NULL, "IMG_LoadTexture Error: %s\n", IMG_GetError())

    SDL_RenderSetLogicalSize(state.renderer, 1000, 1000);
    while (!state.quit) {
        handleInput();

        SDL_SetRenderDrawColor(state.renderer, 70, 70, 70, 255);
        SDL_RenderClear(state.renderer);

        SDL_Rect square = {};
        square.x = 0;
        square.y = 0;
        square.w = 1000;
        square.h = 1000;

        SDL_SetRenderDrawColor(state.renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(state.renderer, &square);

        SDL_RenderCopy(state.renderer, gTexture, NULL, &square);

        SDL_RenderPresent(state.renderer);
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

    state.renderer = SDL_CreateRenderer(state.window, -1, SDL_RENDERER_ACCELERATED);
    if (state.renderer == NULL) {
        SDL_DestroyWindow(state.window);
        state.window = NULL;
        fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }

    ASSERT(IMG_Init(IMG_INIT_PNG), "SDL_image Error: %s\n", IMG_GetError());
}

static inline void
handleInput() {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
            case SDL_QUIT:
                state.quit = true;
            case SDL_KEYDOWN:
                switch (ev.key.keysym.sym) {
                    case SDLK_w:
                        printf("%i\n", 1);
                        break;
                    case SDLK_a:
                        printf("%i\n", 2);
                        break;
                    case SDLK_d:
                        printf("%i\n", 3);
                        break;
                    case SDLK_s:
                        printf("%i\n", 4);
                        break;
                }
            case SDL_WINDOWEVENT:
                switch (ev.window.event) {
                    case SDL_WINDOWEVENT_RESIZED:
                        needResize = true;
                        handleWinResize();
                        break;
                }
        }
        break;
    }
}

static inline void
handleWinResize() {
    if (needResize) {
        int width;
        int height;
        SDL_GetWindowSize(state.window, &width, &height);
        float aspectRatio = (float)width / (float)height;

        if (aspectRatio != ASPECT_RATIO) {
            if (aspectRatio > ASPECT_RATIO) {
                height = (1.0f / ASPECT_RATIO) * width;
            } else {
                width = ASPECT_RATIO * height;
            }
            printf("Setting window size to %d, %d, aspect ratio: %f\n",
                   width, height, (float)width / (float)height);
        }
        SDL_SetWindowSize(state.window, width, height);
        needResize = false;
    }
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
