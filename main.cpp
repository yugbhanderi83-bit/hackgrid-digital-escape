#include <SDL2/SDL.h>
#include <emscripten.h>

SDL_Window* window;
SDL_Renderer* renderer;

void loop() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {}

    SDL_SetRenderDrawColor(renderer, 10, 20, 40, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 255, 120, 255);
    SDL_Rect box = {300, 200, 200, 100};
    SDL_RenderFillRect(renderer, &box);

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer(800, 600, 0, &window, &renderer);
    emscripten_set_main_loop(loop, 0, 1);
    return 0;
}
