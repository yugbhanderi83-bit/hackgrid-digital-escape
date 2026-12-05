#include <SDL2/SDL.h>
#include <emscripten.h>
#include <iostream>
#include <string>

SDL_Window* window;
SDL_Renderer* renderer;
SDL_Rect box = {300, 200, 200, 100};

std::string answer = "";
const std::string secret = "HACK";
int state = 0; // 0 = waiting, 1 = correct, 2 = wrong

void loop() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_TEXTINPUT) {
            answer += e.text.text;
            std::cout << "Typing: " << answer << std::endl;
        }
        if (e.type == SDL_KEYDOWN) {
            if (e.key.keysym.sym == SDLK_BACKSPACE && !answer.empty()) {
                answer.pop_back();
                std::cout << "Typing: " << answer << std::endl;
            }
            if (e.key.keysym.sym == SDLK_RETURN) {
                if (answer == secret) {
                    state = 1;
                    std::cout << "Correct! Room unlocked." << std::endl;
                } else {
                    state = 2;
                    std::cout << "Wrong answer. Try again." << std::endl;
                }
                answer = "";
            }
        }
    }

    SDL_SetRenderDrawColor(renderer, 10, 20, 40, 255);
    SDL_RenderClear(renderer);

    if (state == 1)      SDL_SetRenderDrawColor(renderer, 0, 255, 120, 255);
    else if (state == 2) SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);
    else                 SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    SDL_RenderFillRect(renderer, &box);

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer(800, 600, 0, &window, &renderer);
    SDL_StartTextInput();
    emscripten_set_main_loop(loop, 0, 1);
    return 0;
}
