#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <emscripten.h>
#include <string>
#include <vector>
#include <cctype>

struct Puzzle {
    std::string title;
    std::string prompt;
    std::string answer;
    std::vector<std::string> hints;
};

enum State { PLAYING, WON, LOST };

SDL_Window* window;
SDL_Renderer* renderer;
TTF_Font* fontBig;
TTF_Font* font;
TTF_Font* fontSmall;

const SDL_Color GREEN  = {0, 255, 120, 255};
const SDL_Color WHITE  = {255, 255, 255, 255};
const SDL_Color YELLOW = {255, 220, 100, 255};
const SDL_Color RED    = {255, 80, 80, 255};
const SDL_Color GREY   = {120, 130, 150, 255};
const SDL_Color PANEL  = {20, 35, 65, 255};
const SDL_Color DARK   = {45, 55, 80, 255};

const int MAX_LIVES = 3;

std::vector<Puzzle> puzzles = {
    {"Room 1: Encrypted Room",
     "Decode this Caesar cipher (every letter was shifted forward by 1):\n\nIBDL",
     "HACK",
     {"Shift each letter BACK by 1.", "I becomes H.", "The answer is HACK."}},
    {"Room 2: Binary Vault",
     "The vault code is the decimal value of this binary number:\n\n1010",
     "10",
     {"Read the bits as 8, 4, 2, 1.", "8 + 2 = ?"}},
    {"Room 3: Suspicious Inbox",
     "Email from support@paypa1.com: \"Your account is locked! Send your password now.\"\n\nWhat is this kind of attack called? (one word)",
     "PHISHING",
     {"It sounds like catching fish, but spelled with PH.", "It starts with the letter P."}}
};

int current = 0;
int hintsUsed = 0;
int score = 0;
int lives = MAX_LIVES;
State state = PLAYING;
std::string answer = "";
std::string message = "Type your answer and press Enter.";
SDL_Color msgColor = {255, 220, 100, 255};

std::string toUpper(std::string s) {
    for (char& c : s) c = std::toupper((unsigned char)c);
    return s;
}

void restart() {
    current = 0;
    hintsUsed = 0;
    score = 0;
    lives = MAX_LIVES;
    answer = "";
    message = "Type your answer and press Enter.";
    msgColor = YELLOW;
    state = PLAYING;
}

void fillRect(SDL_Rect r, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(renderer, &r);
}

void strokeRect(SDL_Rect r, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_RenderDrawRect(renderer, &r);
}

void drawText(TTF_Font* f, const std::string& text, int x, int y, SDL_Color color, int wrap = 700) {
    if (text.empty()) return;
    SDL_Surface* surf = TTF_RenderText_Blended_Wrapped(f, text.c_str(), color, wrap);
    if (!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect dst = {x, y, surf->w, surf->h};
    SDL_RenderCopy(renderer, tex, nullptr, &dst);
    SDL_DestroyTexture(tex);
    SDL_FreeSurface(surf);
}

void drawTextRight(TTF_Font* f, const std::string& text, int right, int y, SDL_Color color) {
    int w = 0, h = 0;
    TTF_SizeText(f, text.c_str(), &w, &h);
    drawText(f, text, right - w, y, color);
}

void drawTextCentered(TTF_Font* f, const std::string& text, int cx, int y, SDL_Color color) {
    int w = 0, h = 0;
    TTF_SizeText(f, text.c_str(), &w, &h);
    drawText(f, text, cx - w / 2, y, color);
}

void submit() {
    if (state != PLAYING || answer.empty()) return;

    if (answer == "?") {
        if (hintsUsed < (int)puzzles[current].hints.size()) {
            message = "Hint: " + puzzles[current].hints[hintsUsed];
            msgColor = YELLOW;
            hintsUsed++;
        } else {
            message = "No more hints.";
            msgColor = YELLOW;
        }
    } else if (toUpper(answer) == puzzles[current].answer) {
        int points = 100 - hintsUsed * 20;
        score += points;
        message = "Correct! +" + std::to_string(points) + " points.";
        msgColor = GREEN;
        current++;
        hintsUsed = 0;
        if (current >= (int)puzzles.size()) state = WON;
    } else {
        lives--;
        if (lives <= 0) {
            state = LOST;
        } else {
            message = "Wrong answer! Lives left: " + std::to_string(lives);
            msgColor = RED;
        }
    }
    answer = "";
}

void loop() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN) {
            if (state == PLAYING) submit();
            else restart();
            continue;
        }
        if (state != PLAYING) continue;
        if (e.type == SDL_TEXTINPUT) answer += e.text.text;
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE && !answer.empty())
            answer.pop_back();
    }

    SDL_SetRenderDrawColor(renderer, 10, 20, 40, 255);
    SDL_RenderClear(renderer);

    // ----- top bar -----
    fillRect({0, 0, 800, 70}, PANEL);
    drawText(fontBig, "HackGrid", 30, 16, GREEN);

    drawText(fontSmall, "LIVES", 300, 24, GREY);
    for (int i = 0; i < MAX_LIVES; i++) {
        SDL_Rect heart = {370 + i * 36, 20, 28, 28};
        fillRect(heart, i < lives ? RED : DARK);
    }
    drawTextRight(font, "Score: " + std::to_string(score), 770, 20, WHITE);

    // ----- room progress bar -----
    for (int i = 0; i < (int)puzzles.size(); i++) {
        SDL_Color c = DARK;
        if (i < current) c = GREEN;
        else if (i == current && state == PLAYING) c = YELLOW;
        fillRect({30 + i * 250, 88, 240, 10}, c);
    }

    if (state == PLAYING) {
        drawText(fontBig, puzzles[current].title, 30, 118, YELLOW);

        // puzzle panel
        SDL_Rect panel = {30, 175, 740, 170};
        fillRect(panel, PANEL);
        strokeRect(panel, GREEN);
        drawText(font, puzzles[current].prompt, 50, 190, WHITE, 700);

        // input box
        SDL_Rect input = {30, 365, 740, 56};
        fillRect(input, {5, 12, 28, 255});
        strokeRect(input, GREEN);
        std::string cursor = ((SDL_GetTicks() / 500) % 2 == 0) ? "_" : " ";
        drawText(font, "Answer: " + answer + cursor, 48, 378, GREEN);
        drawText(fontSmall, "Type ? for a hint (costs 20 points)", 30, 430, GREY);

        // message
        drawText(font, message, 30, 475, msgColor, 740);
    } else {
        SDL_Rect panel = {100, 170, 600, 280};
        fillRect(panel, PANEL);
        if (state == WON) {
            strokeRect(panel, GREEN);
            drawTextCentered(fontBig, "YOU ESCAPED!", 400, 215, GREEN);
            drawTextCentered(font, "Final score: " + std::to_string(score), 400, 290, WHITE);
        } else {
            strokeRect(panel, RED);
            drawTextCentered(fontBig, "GAME OVER", 400, 215, RED);
            drawTextCentered(font, "Score: " + std::to_string(score), 400, 290, WHITE);
        }
        drawTextCentered(font, "Press Enter to play again", 400, 370, YELLOW);
    }

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    SDL_CreateWindowAndRenderer(800, 600, 0, &window, &renderer);
    fontBig = TTF_OpenFont("font.ttf", 32);
    font = TTF_OpenFont("font.ttf", 24);
    fontSmall = TTF_OpenFont("font.ttf", 18);
    SDL_StartTextInput();
    emscripten_set_main_loop(loop, 0, 1);
    return 0;
}
