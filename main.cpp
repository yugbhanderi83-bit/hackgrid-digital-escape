#include <SDL2/SDL.h>
#include <emscripten.h>
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

struct Puzzle {
    std::string title;
    std::string prompt;
    std::string answer;
    std::vector<std::string> hints;
};

SDL_Window* window;
SDL_Renderer* renderer;
SDL_Rect box = {300, 200, 200, 100};

std::vector<Puzzle> puzzles = {
    {"Room 1: Encrypted Room",
     "Decode this Caesar cipher (shift 1): IBDL",
     "HACK",
     {"Shift each letter BACK by 1.", "I becomes H.", "The answer is HACK."}},
    {"Room 2: Binary Vault",
     "Convert binary 1010 to decimal.",
     "10",
     {"Read the bits as 8, 4, 2, 1.", "8 + 2 = ?"}},
    {"Room 3: Suspicious Inbox",
     "An email from 'paypa1.com' asks for your password. Type: PHISHING or SAFE",
     "PHISHING",
     {"Look closely at the domain name.", "Is 'paypa1' spelled correctly?"}}
};

int current = 0;
int hintsUsed = 0;
int score = 0;
std::string answer = "";
bool finished = false;

std::string toUpper(std::string s) {
    for (char& c : s) c = std::toupper((unsigned char)c);
    return s;
}

void showPuzzle() {
    std::cout << "\n=== " << puzzles[current].title << " ===" << std::endl;
    std::cout << puzzles[current].prompt << std::endl;
    std::cout << "(Type your answer and press Enter. Type ? for a hint.)" << std::endl;
}

void submit() {
    if (answer.empty()) return;

    if (answer == "?") {
        if (hintsUsed < (int)puzzles[current].hints.size()) {
            std::cout << "Hint: " << puzzles[current].hints[hintsUsed] << std::endl;
            hintsUsed++;
        } else {
            std::cout << "No more hints." << std::endl;
        }
    } else if (toUpper(answer) == puzzles[current].answer) {
        int points = 100 - hintsUsed * 20;
        score += points;
        std::cout << "Correct! +" << points << " points. Total: " << score << std::endl;
        current++;
        hintsUsed = 0;
        if (current >= (int)puzzles.size()) {
            finished = true;
            std::cout << "\nYou escaped! Final score: " << score << std::endl;
        } else {
            showPuzzle();
        }
    } else {
        std::cout << "Wrong answer. Try again." << std::endl;
    }
    answer = "";
}

void loop() {
    SDL_Event e;
    while (SDL_PollEvent(&e) && !finished) {
        if (e.type == SDL_TEXTINPUT) {
            answer += e.text.text;
        }
        if (e.type == SDL_KEYDOWN) {
            if (e.key.keysym.sym == SDLK_BACKSPACE && !answer.empty()) answer.pop_back();
            if (e.key.keysym.sym == SDLK_RETURN) submit();
        }
    }

    SDL_SetRenderDrawColor(renderer, 10, 20, 40, 255);
    SDL_RenderClear(renderer);

    if (finished) SDL_SetRenderDrawColor(renderer, 0, 255, 120, 255);
    else          SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    SDL_RenderFillRect(renderer, &box);

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer(800, 600, 0, &window, &renderer);
    SDL_StartTextInput();
    showPuzzle();
    emscripten_set_main_loop(loop, 0, 1);
    return 0;
}
