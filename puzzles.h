#pragma once
#include <string>
#include <vector>

// One puzzle = one room.
// To add a new room, add one more entry to the list below.
struct Puzzle {
    std::string title;   // room name
    std::string story;   // one story line shown above the puzzle
    std::string prompt;  // the question
    std::string answer;  // the correct answer (capital letters)
    std::vector<std::string> hints;
};

inline std::vector<Puzzle> puzzles = {
    {"Room 1: Encrypted Room",
     "Door 1 is sealed with a scrambled access code. W4RD3N hid the password with a Caesar cipher.",
     "Decode this Caesar cipher (every letter was shifted forward by 1):\n\nIBDL",
     "HACK",
     {"Shift each letter BACK by 1.", "I becomes H.", "The answer is HACK."}},
    {"Room 2: Binary Vault",
     "The vault door has a binary keypad. Computers count in 1s and 0s, and so must you.",
     "The vault code is the decimal value of this binary number:\n\n1010",
     "10",
     {"Read the bits as 8, 4, 2, 1.", "8 + 2 = ?"}},
    {"Room 3: Suspicious Inbox",
     "You reach a guard's terminal. An email is waiting. Spot the trick and the final door opens.",
     "Email from support@paypa1.com: \"Your account is locked! Send your password now.\"\n\nWhat is this kind of attack called? (one word)",
     "PHISHING",
     {"It sounds like catching fish, but spelled with PH.", "It starts with the letter P."}}
};
