# HackGrid: Digital Escape

A browser-based escape-room puzzle game made for SDSLabs Winter of Code.

You are Subject 0x1, a hacker locked inside NULL-SEC, a prison made of code. Solve a puzzle in each room to unlock the next door and escape. Wrong answers trigger alarms, and three alarms put the prison into lockdown.

## Rooms

1. Encrypted Room - decode a Caesar cipher (basic cryptography)
2. Binary Vault - convert binary to decimal (number systems)
3. Suspicious Inbox - spot a phishing email (cybersecurity awareness)
4. Network Maze - trace a data path through routers (networking)

## Features

- Story intro and how-to-play screens
- 3 lives, hints that cost points, and a score
- Answers are not case-sensitive
- After each room, the game explains why the answer is correct
- Progress is saved in the browser, so you can continue later
- Puzzles are stored in one file (`puzzles.h`), so adding a room is one small edit
- Animated neon interface

## Built with

- C++
- SDL2 and SDL2_ttf
- Emscripten (WebAssembly)
- Git and GitHub

## Project files

- `main.cpp` - game loop, drawing and input
- `puzzles.h` - all puzzle data (questions, answers, hints, explanations)
- `save.h` - saving and loading progress in the browser

## How to add a new room

Open `puzzles.h` and add one more entry to the `puzzles` list with a title, short name, story line, question, answer, hints and explanation. The progress bar and game flow adjust automatically.

## How to run

You need Emscripten installed (for example `brew install emscripten` on macOS) and a font file named `font.ttf` in the project folder.

    em++ main.cpp -o index.html -sUSE_SDL=2 -sUSE_SDL_TTF=2 --preload-file font.ttf
    python3 -m http.server 8000

Then open http://localhost:8000/index.html in your browser.

## Planned

- Final Lock room that combines clues from earlier rooms
- New Game option to reset saved progress
- More puzzle types
