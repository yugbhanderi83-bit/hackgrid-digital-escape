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
     "Decode this Caesar cipher (every letter was shifted forward by 1):\n\nIBDL",
     "HACK",
     {"Shift each letter BACK by 1.", "I becomes H.", "The answer is HACK."},
     "A Caesar cipher shifts every letter by a fixed number. IBDL was shifted forward by 1, so we shift each letter back by 1: I becomes H, B becomes A, D becomes C, L becomes K. The message is HACK."},

    {"Room 2: Binary Vault", "BINARY",
     "The vault door has a binary keypad. Computers count in 1s and 0s, and so must you.",
     "The vault code is the decimal value of this binary number:\n\n1010",
     "10",
     {"Read the bits as 8, 4, 2, 1.", "8 + 2 = ?"},
     "Binary uses only 0 and 1. Each position is worth double the one to its right: 8, 4, 2, 1. In 1010 the 1s sit under 8 and 2, so 8 + 2 = 10."},

    {"Room 3: Logic Gates", "LOGIC",
     "The next door is wired to a logic gate. Feed it the right input and it opens.",
     "An AND gate gives 1 only when both bits are 1.\n\n1100 AND 1010 = ?  (answer in 4 bits)",
     "1000",
     {"Go column by column: 1&1, 1&0, 0&1, 0&0.", "Only 1 AND 1 gives 1. Every other pair gives 0."},
     "An AND gate outputs 1 only when both inputs are 1. Column by column: 1&1=1, 1&0=0, 0&1=0, 0&0=0. That gives 1000. Logic gates are the building blocks inside every processor."},

    {"Room 4: Pattern Lock", "PATTERN",
     "A panel of glowing numbers blocks the corridor. The guards change the pattern every day.",
     "Find the next number in the sequence:\n\n1, 4, 9, 16, 25, ?",
     "36",
     {"Look at the gaps: 3, 5, 7, 9...", "These are square numbers: 1x1, 2x2, 3x3..."},
     "These are square numbers: 1x1, 2x2, 3x3, 4x4, 5x5. The next is 6x6 = 36. The gaps also grow by 2 each time: 3, 5, 7, 9, 11."},

    {"Room 5: Network Maze", "NETWORK",
     "A maze of routers guards the control room. Trace the path your data takes to reach the server.",
     "Data travels along this path:\nPC > R1 > R2 > R3 > R4 > R5 > Server\n\nHow many cables does it cross?",
     "6",
     {"Count the gaps between devices, not the devices.", "PC to R1 is cable number 1."},
     "Cables are the links between devices. The path has 7 devices in a line: PC, R1 to R5, and the Server. N devices in a line always have N - 1 links between them, so 7 - 1 = 6 cables."},

    {"Room 6: Server Logs", "LOGS",
     "Alarms are ringing. W4RD3N's log shows someone is attacking the prison network. Find them.",
     "Failed logins in the server log:\n10.0.0.5 x2    10.0.0.9 x1\n10.0.0.7 x41   10.0.0.3 x3\nWhich IP is the attacker? (last number)",
     "7",
     {"Attackers try again and again.", "Look for the biggest count."},
     "A brute-force attack tries many passwords quickly, so one address shows a huge number of failed logins. 10.0.0.7 failed 41 times, while the others failed only 1 to 3 times, like normal typing mistakes."},

    {"Room 7: Firewall", "FIREWALL",
     "A firewall guards this corridor. Know which rule stops you and you can slip through.",
     "Firewall rules, first match wins:\n1) ALLOW port 80   2) BLOCK port 22   3) ALLOW all\nA packet arrives on port 22. Which rule number decides?",
     "2",
     {"Check the rules from top to bottom.", "Rule 1 is for port 80, so it does not match."},
     "A firewall checks rules from the top and stops at the first match. Rule 1 is for port 80, so it is skipped. Rule 2 blocks port 22, so it matches and decides. Rule 3 is never reached."},

    {"Room 8: ASCII Terminal", "ASCII",
     "A guard terminal only speaks in numbers. Every letter has a secret number code.",
     "Computers store letters as numbers.\nA = 65, B = 66, C = 67 ...\n\nWhat is the code for the letter H?",
     "72",
     {"Count how many letters H is after A.", "A is 1st, so H is the 8th letter. Add 7 to 65."},
     "ASCII gives every character a number, and letters follow in order. H is the 8th letter, 7 steps after A, so 65 + 7 = 72."},

    {"Room 9: Data Storage", "BITS",
     "The archive door measures files in bits and bytes. Convert the size to open it.",
     "A file is 3 bytes long.\n1 byte = 8 bits.\n\nHow many bits is the file?",
     "24",
     {"Multiply, do not add.", "3 x 8 = ?"},
     "A bit is a single 0 or 1, and a byte is a group of 8 bits. Three bytes hold 3 x 8 = 24 bits. File sizes in memory and on the network are all built from bits."},

    {"Room 10: PIN Vault", "BRUTE FORCE",
     "The vault uses a PIN. An attacker would just try every combination. How long would that take?",
     "A lock uses a 4-digit PIN (0000 to 9999).\n\nHow many different PINs must a brute-force attacker try, at most?",
     "10000",
     {"Each digit has 10 options: 0 to 9.", "10 x 10 x 10 x 10 = ?"},
     "Each of the 4 digits can be 0 to 9, so there are 10 x 10 x 10 x 10 = 10000 combinations. Every extra digit makes the attacker's job 10 times harder, which is why longer passwords are safer."},

    {"Room 11: Code Trace", "CODE TRACE",
     "A guard script keeps the doors locked. If you can read it, you know what it will do.",
     "Read this code:\nx = 2\nrepeat 3 times: x = x * 2\nWhat is x at the end?",
     "16",
     {"Do the loop one round at a time.", "Round 1: 4. Round 2: 8. Round 3: ?"},
     "Trace the loop step by step. Start x = 2. Round 1: 2 x 2 = 4. Round 2: 4 x 2 = 8. Round 3: 8 x 2 = 16. Reading code step by step like this is how programmers find bugs."},

    {"Room 12: Route Planner", "ROUTES",
     "Data packets must reach the exit server. Find the cheapest path through the network.",
     "Find the cheapest route from A to D.\nA-B: 2   B-D: 6\nA-C: 5   C-D: 4\nWhat is the lowest total cost?",
     "8",
     {"There are two routes: via B and via C.", "Add up the cost of each route, then compare."},
     "There are two routes. Via B: 2 + 6 = 8. Via C: 5 + 4 = 9. The cheapest is 8. Routers solve this kind of graph problem all the time to choose the best path."},

    {"Room 13: Checksum", "CHECKSUM",
     "Corrupted data would trigger the alarms. W4RD3N checks every packet with a checksum.",
     "A checksum is the sum of all digits.\n\nWhat is the checksum of 4821?",
     "15",
     {"Add the digits one by one.", "4 + 8 + 2 + 1 = ?"},
     "A checksum is a small number calculated from the data. Here, 4 + 8 + 2 + 1 = 15. If any digit changes in transit, the checksum changes too, so the receiver knows the data was damaged."},

    {"Room 14: Guessing Game", "SEARCH",
     "The second-to-last door asks for a secret number. A smart guess strategy always wins fast.",
     "Guess a secret number from 1 to 15.\nYou are told 'higher' or 'lower' each time.\nBest strategy: most guesses you could need?",
     "4",
     {"Always guess the middle number.", "15 numbers become 7, then 3, then 1."},
     "Guessing the middle each time halves the choices: 15 numbers become 7, then 3, then 1, and the next guess finds it. That is 4 guesses at most. This idea is called binary search."},

    {"Room 15: Final Lock", "FINAL",
     "This is it. The master lock remembers every door you opened. Prove that you remember too.",
     "The final door needs ONE code.\nType your Room 1 answer, then your Room 4 answer, with no space between them.",
     "HACK36",
     {"Room 1's answer was a word.", "Room 4's answer was a number. Put them side by side."},
     "The final lock combines clues from earlier rooms: HACK from Room 1 and 36 from Room 4 give HACK36. Real systems also combine several secrets, such as a password plus a code."}
};
