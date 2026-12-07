#pragma once
#include <string>
#include <vector>

// One puzzle = one room.
// To add a new room, add one more entry to the list below.
struct Puzzle {
    std::string title;      // room name
    std::string shortName;  // short label for the progress bar
    std::string story;      // one story line shown above the puzzle
    std::string prompt;     // the question (keep it to about 4 lines)
    std::string answer;     // the correct answer
    std::vector<std::string> hints;
    std::string explanation; // shown after the room is solved
};

inline std::vector<Puzzle> puzzles = {
    {"Room 1: Encrypted Room", "ENCRYPTED",
     "Door 1 is sealed with a scrambled access code. W4RD3N hid the password with a Caesar cipher.",
     "Decode this Caesar cipher (every letter was shifted forward by 1):\n\nIBDL",
     "HACK",
     {"Shift each letter BACK by 1.", "I becomes H.", "The answer is HACK."},
     "A Caesar cipher shifts every letter by a fixed number. IBDL was shifted forward by 1, so we shift each letter back by 1: I becomes H, B becomes A, D becomes C, L becomes K. The message is HACK."},
    {"Room 2: Binary Vault", "BINARY VAULT",
     "The vault door has a binary keypad. Computers count in 1s and 0s, and so must you.",
     "The vault code is the decimal value of this binary number:\n\n1010",
     "10",
     {"Read the bits as 8, 4, 2, 1.", "8 + 2 = ?"},
     "Binary uses only 0 and 1. Each position is worth double the one to its right: 8, 4, 2, 1. In 1010 the 1s sit under 8 and 2, so 8 + 2 = 10."},
    {"Room 3: Suspicious Inbox", "INBOX",
     "You reach a guard's terminal. An email is waiting. Spot the trick and the next door opens.",
     "Email from support@paypa1.com: \"Your account is locked! Send your password now.\"\n\nWhat is this kind of attack called? (one word)",
     "PHISHING",
     {"It sounds like catching fish, but spelled with PH.", "It starts with the letter P."},
     "Phishing is a fake message that tricks you into giving away private details. Red flags here: a fake domain (paypa1 has the number 1 instead of the letter l), a scary urgent tone, and a request for your password."},
    {"Room 4: Network Maze", "NETWORK MAZE",
     "The last door is guarded by a maze of routers. Trace the path your data takes to reach the server.",
     "Data travels along this path:\nPC > Router A > Router B > Router C > Server\n\nHow many cables does it cross?",
     "4",
     {"Count the gaps between devices, not the devices.", "PC to Router A is cable number 1."},
     "Cables are the links between devices. PC to A, A to B, B to C and C to Server make 4 links. A path of 5 devices always has 4 links between them."}
};
