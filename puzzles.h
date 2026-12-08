#pragma once
#include <string>
#include <vector>

// One puzzle = one room.
// To add a new room, add one more entry to the list below.
// Keep each prompt to 4 lines and each explanation under about 260 characters.
struct Puzzle {
    std::string title;      // room name
    std::string shortName;  // short label for the progress bar
    std::string story;      // one short story line shown above the puzzle
    std::string prompt;     // the question
    std::string answer;     // the correct answer
    std::vector<std::string> hints;
    std::string explanation; // shown after the room is solved
};

inline std::vector<Puzzle> puzzles = {
    {"Room 1: Encrypted Room", "CIPHER",
     "Door 1 is sealed with a scrambled access code. W4RD3N hid the password with a Caesar cipher.",
     "Decode this Caesar cipher (every letter was shifted forward by 3):\n\nKDFN",
     "HACK",
     {"Shift each letter BACK by 3.", "K goes back 3 steps: K, J, I, H.", "The answer is HACK."},
     "A Caesar cipher shifts every letter by a fixed number. KDFN was shifted forward by 3, so we shift each letter back by 3: K becomes H, D becomes A, F becomes C, N becomes K. The message is HACK."},

    {"Room 2: Binary Vault", "BINARY",
     "The vault door has a binary keypad. Computers count in 1s and 0s, and so must you.",
     "The vault code is the decimal value of this binary number:\n\n101101",
     "45",
     {"Read the bits as 32, 16, 8, 4, 2, 1.", "The 1s sit under 32, 8, 4 and 1."},
     "Binary uses only 0 and 1. Each position is worth double the one to its right: 32, 16, 8, 4, 2, 1. In 101101 the 1s sit under 32, 8, 4 and 1, so 32 + 8 + 4 + 1 = 45."},

    {"Room 3: Logic Gates", "LOGIC",
     "The next door is wired to two logic gates in a row. Feed it the right input and it opens.",
     "AND = 1 only if both bits are 1.\nOR = 1 if at least one bit is 1.\n\n(1100 AND 1010) OR 0011 = ?",
     "1011",
     {"Do the brackets first: 1100 AND 1010.", "The AND gives 1000. Now OR that with 0011."},
     "First, 1100 AND 1010 gives 1000 (a bit stays 1 only if both are 1). Then 1000 OR 0011 gives 1011 (a bit is 1 if either is 1). Logic gates like these are the building blocks inside every processor."},

    {"Room 4: Pattern Lock", "PATTERN",
     "A panel of glowing numbers blocks the corridor. The guards change the pattern every day.",
     "Find the next number in the sequence:\n\n2, 6, 12, 20, 30, ?",
     "42",
     {"Look at the gaps between numbers.", "The gaps are 4, 6, 8, 10. What comes next?"},
     "The gaps are 4, 6, 8, 10, growing by 2 each time. The next gap is 12, and 30 + 12 = 42. Another view: each number is n x (n+1): 1x2, 2x3, 3x4, 4x5, 5x6, 6x7 = 42."},

    {"Room 5: Network Maze", "NETWORK",
     "A maze of routers guards the control room. Every machine here is wired to every other one.",
     "5 computers. Every computer has a direct\ncable to every other computer.\n\nHow many cables in total?",
     "10",
     {"Each computer connects to 4 others.", "Every cable is shared by two computers, so do not count it twice."},
     "Each computer connects to the 4 others, so 5 x 4 = 20, but every cable is counted twice (once from each end). 20 / 2 = 10 cables. This is called a full mesh network."},

    {"Room 6: Server Logs", "LOGS",
     "Alarms are ringing. W4RD3N's log shows someone is attacking the prison network. Find them.",
     "Failed logins, by last number of the IP:\n4, 8, 4, 6, 6, 8, 6, 6, 4\nWhich IP number appears most often?",
     "6",
     {"Attackers try again and again.", "Count how many times each number appears."},
     "An attacker keeps trying, so their address appears again and again in the failed-login log. 6 appears 4 times, 4 appears 3 times and 8 appears 2 times. Counting repeats in logs is how security teams spot attacks."},

    {"Room 7: Firewall", "FIREWALL",
     "A firewall guards this corridor. Know which rule stops you and you can understand it.",
     "Rules, first match wins:\n1) BLOCK ip 10.0.0.9   2) ALLOW port 80\n3) BLOCK port 80       4) ALLOW all\nPacket from 10.0.0.9 on port 80. Which rule decides?",
     "1",
     {"Check the rules from top to bottom.", "Does rule 1 match the packet's IP address?"},
     "Firewalls check rules from the top and stop at the first match. The packet is from 10.0.0.9, so rule 1 matches immediately and blocks it. Rule 2 would allow port 80, but it is never reached."},

    {"Room 8: ASCII Terminal", "ASCII",
     "A guard terminal only speaks in numbers. Every letter has a secret number code.",
     "Computers store letters as numbers.\nA = 65, B = 66, C = 67 ...\n\nWhat is the code for the letter Q?",
     "81",
     {"Count how many steps Q is after A.", "Q is the 17th letter, so add 16 to 65."},
     "ASCII gives every character a number, and letters follow in order. Q is the 17th letter, 16 steps after A, so 65 + 16 = 81."},

    {"Room 9: Data Storage", "BITS",
     "The archive door measures files in bits and bytes. Convert the sizes to open it.",
     "File A is 5 bytes long. File B is 12 bits long.\n1 byte = 8 bits.\n\nHow many bits in total?",
     "52",
     {"Convert the bytes to bits first.", "5 x 8 = 40. Then add the other file."},
     "A byte is 8 bits. 5 bytes = 5 x 8 = 40 bits. Add the extra 12 bits: 40 + 12 = 52. Mixing units is a common trap, so always convert everything to the same unit first."},

    {"Room 10: PIN Vault", "BRUTE FORCE",
     "The vault uses a PIN. An attacker would just try every combination. How long would that take?",
     "A lock uses a 4-digit PIN.\nEvery digit can only be 1, 2, 3 or 4.\n\nHow many PINs must an attacker try, at most?",
     "256",
     {"Each digit has 4 options.", "4 x 4 x 4 x 4 = ?"},
     "Each of the 4 digits can be one of 4 values, so there are 4 x 4 x 4 x 4 = 256 combinations. More options per digit, or more digits, multiplies the attacker's work, which is why long, varied passwords are safer."},

    {"Room 11: Code Trace", "CODE TRACE",
     "A guard script keeps the doors locked. If you can read it, you know what it will do.",
     "Read this code:\nx = 1\nrepeat 4 times: x = x * 2 + 1\nWhat is x at the end?",
     "31",
     {"Do the loop one round at a time.", "Round 1: 3. Round 2: 7. Round 3: 15. Round 4: ?"},
     "Trace the loop step by step. Start x = 1. Round 1: 1x2+1 = 3. Round 2: 3x2+1 = 7. Round 3: 7x2+1 = 15. Round 4: 15x2+1 = 31. Reading code step by step is how programmers find bugs."},

    {"Room 12: Route Planner", "ROUTES",
     "Data packets must reach the exit server. Find the cheapest path through the network.",
     "Cheapest route from A to D?\nA-B: 4   B-D: 5   C-B: 1\nA-C: 2   C-D: 7\nWhat is the lowest total cost?",
     "8",
     {"There are three routes, not two.", "One route goes A to C to B to D."},
     "A-B-D costs 4 + 5 = 9 and A-C-D costs 2 + 7 = 9. But A-C-B-D costs 2 + 1 + 5 = 8, which is cheaper. Routers solve this kind of shortest-path problem to choose the best route."},

    {"Room 13: Checksum", "CHECKSUM",
     "Corrupted data would trigger the alarms. W4RD3N checks every packet with a checksum.",
     "Checksum: add all the digits, then repeat\non the result until one digit is left.\n\nChecksum of 7986?",
     "3",
     {"First add 7 + 9 + 8 + 6.", "You get 30. That is two digits, so add again."},
     "Add the digits: 7 + 9 + 8 + 6 = 30. Add again until one digit is left: 3 + 0 = 3. If a digit changes in transit, the checksum usually changes too, so the receiver knows the data was damaged."},

    {"Room 14: Guessing Game", "SEARCH",
     "The second-to-last door asks for a secret number. A smart guess strategy always wins fast.",
     "Guess a secret number from 1 to 100.\nYou are told 'higher' or 'lower' each time.\n\nUsing the best strategy, most guesses needed?",
     "7",
     {"Always guess the middle number.", "100 becomes 50, 25, 12, 6, 3, 1. Count the guesses."},
     "Guessing the middle halves the options each time: 100 becomes 50, 25, 12, 6, 3, 1. That takes 7 guesses at most, because 2 to the power of 7 is 128, which covers 100 numbers. This is called binary search."},

    {"Room 15: Final Lock", "FINAL",
     "This is it. The master lock is protected by two layers. Use every skill from the rooms behind you.",
     "Decode this master code in 2 steps:\n1) Each byte is an ASCII letter (A = 65).\n2) Shift every letter BACK by 1.\n01000111 01010011 01000110 01000110",
     "FREE",
     {"Convert each byte to decimal first (128, 64, 32, 16, 8, 4, 2, 1).", "01000111 = 71, and A is 65, so 71 is the 7th letter: G.", "Layer 1 gives GSFF. Now shift each letter back by 1."},
     "Layer 1: each byte is an ASCII code. 01000111 = 71 = G, and the rest give S, F, F, so GSFF. Layer 2: shift each letter back by 1 (a Caesar cipher) to get FREE. Real systems stack several layers like this."}
};
