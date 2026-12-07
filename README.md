# HackGrid: Digital Escape

A browser-based escape-room puzzle game made for SDSLabs Winter of Code.

You are Subject 0x1, a hacker locked inside NULL-SEC, a prison made of code. Solve a puzzle in each room to unlock the next door and escape. Wrong answers trigger alarms, and three alarms put the prison into lockdown.

## Rooms

1. Encrypted Room - decode a Caesar cipher (basic cryptography)
2. Binary Vault - convert binary to decimal (number systems)
3. Suspicious Inbox - spot a phishing email (cybersecurity awareness)

## Features

- Story intro and how-to-play screens
- 3 lives, hints that cost points, and a score
- Animated neon interface

## Built with

- C++
- SDL2 and SDL2_ttf
- Emscripten (WebAssembly)
- Git and GitHub

## How to run

You need Emscripten installed (for example `brew install emscripten` on macOS) and a font file named `font.ttf` in the project folder.

    em++ main.cpp -o index.html -sUSE_SDL=2 -sUSE_SDL_TTF=2 --preload-file font.ttf
    python3 -m http.server 8000

Then open http://localhost:8000/index.html in your browser.

## Planned

- Save progress in the browser
- Load puzzles from a data file so new rooms are easy to add
- More rooms: Network Maze and Final Lock
