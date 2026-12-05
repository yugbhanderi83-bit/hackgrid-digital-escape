#include <SDL2/SDL.h>
#include <emscripten.h>

SDL_Window* window;
SDL_Renderer* renderer;
SDL_Rect box = {300, 200, 200, 100};
bool clicked = false;

void loop() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            int x = e.button.x;
            int y = e.button.y;
            if (x >= box.x && x <= box.x + box.w &&
                y >= box.y && y <= box.y + box.h) {
                clicked = !clicked;
            }
        }
    }

    SDL_SetRenderDrawColor(renderer, 10, 20, 40, 255);
    SDL_RenderClear(renderer);

    if (clicked) SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);
    else         SDL_SetRenderDrawColor(renderer, 0, 255, 120, 255);
    SDL_RenderFillRect(renderer, &box);

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer(800, 600, 0, &window, &renderer);
    emscripten_set_main_loop(loop, 0, 1);
    return 0;
}
