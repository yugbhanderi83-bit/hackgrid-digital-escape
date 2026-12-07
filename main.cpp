#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <emscripten.h>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include "save.h"
#include "puzzles.h"

struct Confetti { float x, y, vx, vy; SDL_Color c; };

enum State { INTRO, PLAYING, EXPLAIN, WON, LOST };

SDL_Window* window;
SDL_Renderer* renderer;
TTF_Font* fontHuge;
TTF_Font* fontBig;
TTF_Font* font;
TTF_Font* fontSmall;
TTF_Font* fontTiny;

const SDL_Color GREEN  = {0, 255, 120, 255};
const SDL_Color CYAN   = {0, 220, 255, 255};
const SDL_Color PINK   = {255, 60, 140, 255};
const SDL_Color PURPLE = {170, 90, 255, 255};
const SDL_Color WHITE  = {255, 255, 255, 255};
const SDL_Color YELLOW = {255, 220, 100, 255};
const SDL_Color RED    = {255, 70, 90, 255};
const SDL_Color GREY   = {130, 145, 175, 255};
const SDL_Color DARK   = {40, 50, 78, 255};
const SDL_Color PANELA = {12, 22, 48, 225};
const SDL_Color INPUTA = {4, 10, 26, 235};

const int MAX_LIVES = 3;
const int COLS = 40;
const int GLYPHS = 12;

const std::string STORY_TEXT =
    "YEAR 2087. You are Subject 0x1, a hacker caught breaking into a megacorp network.\n\n"
    "Your sentence: life inside NULL-SEC, a prison that exists only as code.\n\n"
    "The warden AI, W4RD3N, locks every door with a puzzle. Crack every door and you walk free.\n\n"
    "But every wrong answer sets off an alarm. Three alarms and the prison goes into permanent lockdown.";

const std::string HOWTO_TEXT =
    "- Read the clue and type your answer.\n\n"
    "- Press Enter to submit it.\n\n"
    "- Type ? for a hint. Each hint costs 20 points.\n\n"
    "- You have 3 lives. A wrong answer triggers an alarm and costs one life.\n\n"
    "- Solve every room to escape.";

int current = 0;
int hintsUsed = 0;
int score = 0;
int dispScore = 0;
int lives = MAX_LIVES;
State state = INTRO;
int introPage = 0;
Uint32 introStart = 0;
std::string answer = "";
std::string message = "Type your answer and press Enter.";
SDL_Color msgColor = {255, 220, 100, 255};

float shake = 0;
int flash = 0;
SDL_Color flashColor = {255, 70, 90, 255};
Uint32 promptStart = 0;

float rainY[COLS];
float rainSpeed[COLS];
SDL_Texture* glyphTex[GLYPHS];
const char* GLYPH_CHARS = "01ABCDEF<>/#";
std::vector<Confetti> confetti;

std::string toUpper(std::string s) {
    for (char& c : s) c = std::toupper((unsigned char)c);
    return s;
}

std::string pad(int v) {
    std::string s = std::to_string(v);
    while (s.size() < 4) s = "0" + s;
    return s;
}

void spawnConfetti() {
    confetti.clear();
    SDL_Color pal[5] = {GREEN, CYAN, PINK, YELLOW, PURPLE};
    for (int i = 0; i < 100; i++) {
        Confetti c;
        c.x = (float)(rand() % 800);
        c.y = (float)(-(rand() % 600));
        c.vx = ((rand() % 100) - 50) / 60.0f;
        c.vy = 1.0f + (rand() % 30) / 10.0f;
        c.c = pal[rand() % 5];
        confetti.push_back(c);
    }
}

void restart() {
    current = 0;
    hintsUsed = 0;
    score = 0;
    dispScore = 0;
    lives = MAX_LIVES;
    answer = "";
    message = "Type your answer and press Enter.";
    msgColor = YELLOW;
    state = PLAYING;
    promptStart = SDL_GetTicks();
    confetti.clear();
}

void fillRect(SDL_Rect r, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(renderer, &r);
}

void strokeRect(SDL_Rect r, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_RenderDrawRect(renderer, &r);
}

void glowRect(SDL_Rect r, SDL_Color c) {
    for (int i = 8; i >= 1; i--) {
        SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, 8 + (8 - i) * 4);
        SDL_Rect g = {r.x - i, r.y - i, r.w + 2 * i, r.h + 2 * i};
        SDL_RenderDrawRect(renderer, &g);
    }
    strokeRect(r, c);
    SDL_Rect in = {r.x + 1, r.y + 1, r.w - 2, r.h - 2};
    strokeRect(in, c);
}

void fillCircle(int cx, int cy, int r, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    for (int dy = -r; dy <= r; dy++) {
        int dx = (int)std::sqrt((float)(r * r - dy * dy));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

void drawHeart(int x, int y, int s, SDL_Color c) {
    const char* rows[6] = {"0110110", "1111111", "1111111", "0111110", "0011100", "0001000"};
    for (int r = 0; r < 6; r++)
        for (int col = 0; col < 7; col++)
            if (rows[r][col] == '1') fillRect({x + col * s, y + r * s, s, s}, c);
}

void drawText(TTF_Font* f, const std::string& text, int x, int y, SDL_Color color, int wrap = 700) {
    if (text.empty()) return;
    SDL_Surface* surf = TTF_RenderText_Blended_Wrapped(f, text.c_str(), color, wrap);
    if (!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_SetTextureAlphaMod(tex, color.a);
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

void drawBackground(Uint32 t) {
    for (int y = 0; y < 600; y += 4) {
        float k = y / 600.0f;
        SDL_Color c = {(Uint8)(8 + 12 * k), (Uint8)(14 - 4 * k), (Uint8)(35 + 15 * k), 255};
        fillRect({0, y, 800, 4}, c);
    }
    SDL_SetRenderDrawColor(renderer, 0, 220, 255, 14);
    for (int x = 0; x < 800; x += 50) SDL_RenderDrawLine(renderer, x, 0, x, 600);
    int off = (t / 40) % 50;
    for (int y = off - 50; y < 600; y += 50) SDL_RenderDrawLine(renderer, 0, y, 800, y);

    for (int c = 0; c < COLS; c++) {
        rainY[c] += rainSpeed[c];
        if (rainY[c] > 600 + 10 * 18) {
            rainY[c] = (float)(-(rand() % 200));
            rainSpeed[c] = 1.0f + (rand() % 20) / 10.0f;
        }
        for (int k = 0; k < 10; k++) {
            int y = (int)rainY[c] - k * 18;
            if (y < -18 || y > 600) continue;
            int g = (c * 5 + k * 3 + t / 250) % GLYPHS;
            int alpha = (k == 0) ? 90 : std::max(4, 46 - k * 5);
            SDL_SetTextureColorMod(glyphTex[g], 0, 255, 120);
            SDL_SetTextureAlphaMod(glyphTex[g], alpha);
            int w = 0, h = 0;
            SDL_QueryTexture(glyphTex[g], nullptr, nullptr, &w, &h);
            SDL_Rect dst = {c * 20 + 4, y, w, h};
            SDL_RenderCopy(renderer, glyphTex[g], nullptr, &dst);
        }
    }
}

void startGame() {
    state = PLAYING;
    promptStart = SDL_GetTicks();
    int room = loadRoom();
    if (room > 0 && room < (int)puzzles.size()) {
        current = room;
        score = loadScore();
        dispScore = score;
        lives = loadLives();
        message = "Welcome back! Progress restored.";
        msgColor = GREEN;
    }
}

std::string trimSpaces(const std::string& s) {
    size_t a = s.find_first_not_of(" \t");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

bool isCorrect(const std::string& typed, const std::string& correct) {
    return toUpper(trimSpaces(typed)) == toUpper(trimSpaces(correct));
}

void advanceRoom() {
    current++;
    hintsUsed = 0;
    promptStart = SDL_GetTicks();
    message = "Type your answer and press Enter.";
    msgColor = YELLOW;
    if (current >= (int)puzzles.size()) {
        state = WON;
        spawnConfetti();
        clearProgress();
    } else {
        state = PLAYING;
    }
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
    } else if (isCorrect(answer, puzzles[current].answer)) {
        int points = 100 - hintsUsed * 20;
        score += points;
        message = "+" + std::to_string(points) + " points";
        msgColor = GREEN;
        flashColor = GREEN;
        flash = 70;
        state = EXPLAIN;
        if (current + 1 < (int)puzzles.size()) saveProgress(current + 1, score, lives);
    } else {
        lives--;
        shake = 14;
        flashColor = RED;
        flash = 90;
        if (lives <= 0) {
            state = LOST;
            clearProgress();
        } else {
            message = "ALARM! Wrong answer. Lives left: " + std::to_string(lives);
            msgColor = RED;
            saveProgress(current, score, lives);
        }
    }
    answer = "";
}

void drawIntro(Uint32 t) {
    // prison bars
    for (int x = 60; x <= 740; x += 40)
        fillRect({x, 40, 6, 520}, {60, 80, 120, 90});
    fillRect({40, 40, 720, 8}, {60, 80, 120, 140});
    fillRect({40, 552, 720, 8}, {60, 80, 120, 140});

    int blink = 150 + (int)(105 * std::sin(t * 0.006f));

    if (introPage == 0) {
        drawTextCentered(fontHuge, "HACKGRID", 400, 140, GREEN);
        drawTextCentered(fontBig, "DIGITAL ESCAPE", 400, 235, CYAN);
        SDL_Rect tag = {150, 320, 500, 90};
        fillRect(tag, PANELA);
        glowRect(tag, PURPLE);
        drawTextCentered(font, "Locked inside a prison made of code.", 400, 335, WHITE);
        drawTextCentered(font, "Solve the puzzles. Break out.", 400, 370, YELLOW);
        drawTextCentered(font, "Press Enter to begin", 400, 470, {255, 220, 100, (Uint8)blink});
    } else if (introPage == 1) {
        drawTextCentered(fontBig, "THE STORY", 400, 55, CYAN);
        SDL_Rect panel = {50, 110, 700, 390};
        fillRect(panel, PANELA);
        glowRect(panel, CYAN);
        size_t n = std::min(STORY_TEXT.size(), (size_t)((t - introStart) / 14));
        drawText(font, STORY_TEXT.substr(0, n), 70, 125, WHITE, 660);
        drawTextCentered(font, "Press Enter to continue", 400, 525, {255, 220, 100, (Uint8)blink});
    } else {
        drawTextCentered(fontBig, "HOW TO ESCAPE", 400, 55, CYAN);
        SDL_Rect panel = {50, 110, 700, 390};
        fillRect(panel, PANELA);
        glowRect(panel, GREEN);
        size_t n = std::min(HOWTO_TEXT.size(), (size_t)((t - introStart) / 10));
        drawText(font, HOWTO_TEXT.substr(0, n), 70, 125, WHITE, 660);
        drawTextCentered(font, "Press Enter to start the escape", 400, 525, {255, 220, 100, (Uint8)blink});
    }
}

void drawGame(Uint32 t, int ox) {
    // top bar
    fillRect({0, 0, 800, 68}, PANELA);
    fillRect({0, 68, 800, 2}, CYAN);
    drawText(fontBig, "HACKGRID", 30, 8, GREEN);
    drawText(fontSmall, "DIGITAL ESCAPE", 32, 44, GREY);

    drawText(fontSmall, "LIVES", 330, 8, GREY);
    for (int i = 0; i < MAX_LIVES; i++)
        drawHeart(330 + i * 40, 32, 4, i < lives ? RED : DARK);

    drawTextRight(fontSmall, "SCORE", 770, 8, GREY);
    drawTextRight(fontBig, pad(dispScore), 770, 26, YELLOW);

    // room progress (adapts to the number of puzzles)
    int total = (int)puzzles.size();
    int left = 100, right = 700;
    for (int i = 0; i < total - 1; i++) {
        int x1 = left + (right - left) * i / (total - 1);
        int x2 = left + (right - left) * (i + 1) / (total - 1);
        fillRect({x1 + 22, 94, x2 - x1 - 44, 4}, i < current ? GREEN : DARK);
    }
    for (int i = 0; i < total; i++) {
        int x = (total == 1) ? 400 : left + (right - left) * i / (total - 1);
        bool done = i < current || (state == EXPLAIN && i == current);
        bool now = (i == current && state == PLAYING);
        SDL_Color col = done ? GREEN : (now ? YELLOW : DARK);
        if (now) {
            int pr = 20 + (int)(3 * std::sin(t * 0.008f));
            fillCircle(x, 96, pr, {255, 220, 100, 60});
        }
        fillCircle(x, 96, 16, col);
        drawTextCentered(fontSmall, std::to_string(i + 1), x, 86, {10, 20, 40, 255});
        drawTextCentered(fontSmall, puzzles[i].shortName, x, 118, done ? GREEN : (now ? YELLOW : GREY));
    }

    if (state == PLAYING) {
        drawText(fontBig, puzzles[current].title, 30 + ox, 146, CYAN);
        drawText(fontSmall, puzzles[current].story, 32 + ox, 186, GREY, 740);

        SDL_Rect panel = {30 + ox, 236, 740, 146};
        fillRect(panel, PANELA);
        glowRect(panel, CYAN);
        const std::string& full = puzzles[current].prompt;
        size_t n = std::min(full.size(), (size_t)((t - promptStart) / 18));
        drawText(font, full.substr(0, n), 50 + ox, 248, WHITE, 700);

        SDL_Rect input = {30 + ox, 398, 740, 56};
        fillRect(input, INPUTA);
        glowRect(input, GREEN);
        std::string cursor = ((t / 500) % 2 == 0) ? "_" : " ";
        drawText(font, "Answer: " + answer + cursor, 48 + ox, 411, GREEN);
        drawText(fontSmall, "Type ? for a hint (costs 20 points)", 32, 466, GREY);

        drawText(font, message, 32, 505, msgColor, 740);
    } else if (state == EXPLAIN) {
        SDL_Rect panel = {30, 160, 740, 340};
        fillRect(panel, PANELA);
        glowRect(panel, GREEN);
        drawText(fontBig, "DOOR UNLOCKED!", 50, 175, GREEN);
        drawText(font, "Answer: " + puzzles[current].answer + "     " + message, 50, 225, YELLOW, 700);
        drawText(fontSmall, "WHY IS THIS THE ANSWER?", 50, 275, GREY);
        drawText(font, puzzles[current].explanation, 50, 305, WHITE, 700);
        drawTextCentered(font, "Press Enter to continue", 400, 530, YELLOW);
    } else {
        SDL_Rect panel = {100, 170, 600, 300};
        fillRect(panel, PANELA);
        if (state == WON) {
            glowRect(panel, GREEN);
            drawTextCentered(fontBig, "YOU ESCAPED!", 400, 205, GREEN);
            drawTextCentered(font, "NULL-SEC could not hold you.", 400, 265, WHITE);
            drawTextCentered(font, "Final score: " + std::to_string(score), 400, 320, YELLOW);
        } else {
            glowRect(panel, RED);
            int a = 150 + (int)(105 * std::sin(t * 0.012f));
            drawTextCentered(fontBig, "LOCKDOWN", 400, 205, {255, 70, 90, (Uint8)a});
            drawTextCentered(font, "W4RD3N sealed the facility.", 400, 265, WHITE);
            drawTextCentered(font, "Score: " + std::to_string(score), 400, 320, YELLOW);
        }
        drawTextCentered(font, "Press Enter to try again", 400, 395, YELLOW);
    }

    if (state == WON) {
        for (auto& c : confetti) {
            c.y += c.vy;
            c.x += c.vx;
            if (c.y > 610) { c.y = -10; c.x = (float)(rand() % 800); }
            fillRect({(int)c.x, (int)c.y, 6, 10}, c.c);
        }
    }
}

void loop() {
    Uint32 t = SDL_GetTicks();

    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN) {
            if (state == INTRO) {
                introPage++;
                introStart = SDL_GetTicks();
                if (introPage > 2) startGame();
            } else if (state == PLAYING) {
                submit();
            } else if (state == EXPLAIN) {
                advanceRoom();
            } else {
                restart();
            }
            continue;
        }
        if (state != PLAYING) continue;
        if (e.type == SDL_TEXTINPUT) answer += e.text.text;
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE && !answer.empty())
            answer.pop_back();
    }

    if (dispScore < score) dispScore = std::min(score, dispScore + 2);
    int ox = (int)(std::sin(t * 0.06f) * shake);
    shake *= 0.92f;
    if (shake < 0.3f) shake = 0;

    drawBackground(t);

    if (state == INTRO) drawIntro(t);
    else drawGame(t, ox);

    // scanlines
    for (int y = 0; y < 600; y += 3) fillRect({0, y, 800, 1}, {0, 0, 0, 22});

    // flash overlay
    if (flash > 0) {
        fillRect({0, 0, 800, 600}, {flashColor.r, flashColor.g, flashColor.b, (Uint8)flash});
        flash -= 5;
        if (flash < 0) flash = 0;
    }

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    SDL_CreateWindowAndRenderer(800, 600, 0, &window, &renderer);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    srand(SDL_GetTicks());

    fontHuge = TTF_OpenFont("font.ttf", 72);
    fontBig = TTF_OpenFont("font.ttf", 32);
    font = TTF_OpenFont("font.ttf", 24);
    fontSmall = TTF_OpenFont("font.ttf", 18);
    fontTiny = TTF_OpenFont("font.ttf", 16);

    for (int i = 0; i < GLYPHS; i++) {
        char buf[2] = {GLYPH_CHARS[i], 0};
        SDL_Surface* s = TTF_RenderText_Blended(fontTiny, buf, {255, 255, 255, 255});
        glyphTex[i] = SDL_CreateTextureFromSurface(renderer, s);
        SDL_FreeSurface(s);
    }
    for (int c = 0; c < COLS; c++) {
        rainY[c] = (float)(-(rand() % 600));
        rainSpeed[c] = 1.0f + (rand() % 20) / 10.0f;
    }

    introStart = SDL_GetTicks();
    promptStart = SDL_GetTicks();
    SDL_StartTextInput();
    emscripten_set_main_loop(loop, 0, 1);
    return 0;
}
