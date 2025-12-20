# 🟩 Wordle Game & Solver 

A **C-language implementation of the Wordle game**, featuring both:
- 🎮 **Player mode** (you guess the word)
- 🤖 **Solver mode** (the computer guesses your word)

This project recreates the original Wordle feedback system and demonstrates basic algorithmic filtering for solving the game.

---

## 📌 Features

### 🎮 Wordle Game
- Guess a hidden word from a dictionary
- Color-coded feedback:
  - 🟩 Green → correct letter & position
  - 🟨 Yellow → correct letter, wrong position
  - 🟥 Red → letter not in the word
- Limited number of attempts
- Random word selection

### 🤖 Wordle Solver
- User thinks of a secret word
- Computer proposes guesses
- User provides feedback using:
  - `G` → Green
  - `Y` → Yellow
  - `R` → Red
- Solver narrows possible words after each guess
- Continues until the word is found or no candidates remain

### 📋 Menu System
- Play Wordle
- Run the Wordle solver
- Exit

---

## 🛠️ Technologies

- **Language:** C
- **Compiler:** GCC / Code::Blocks
- **Libraries:**
  - `stdio.h`
  - `stdlib.h`
  - `string.h`
  - `time.h`

---

## 📂 Project Structure
Wordle-Game-Solver/
│
├── main.c            # Main menu and program entry point
├── wordle_game.c     # Wordle game (player guesses)
├── wordle_solver.c   # Solver logic (computer guesses)
├── dictionary.txt    # List of valid words
├── colors.h          # ANSI color macros
└── README.md         # Project documentation

---
## How to Build
You need a C compiler (like GCC) installed.

### Using GCC directly:
```bash
gcc -Wall -std=c99 src/main.c src/utils.c src/game.c src/solver.c -o wordle
```

### Using Make (if available):
```bash
make
```

## Run??

Run the program to play a random game:
```bash
./wordle
```
Or play with a specific word:
```bash
./wordle apple
```

### Run the Solver
Run the automated solver on a random word:
```bash
./wordle --solve
```
Run the solver on a specific word:
```bash
./wordle --solve crane
```

Example:
Computer guess: CRANE
Feedback: G Y R R G

Author
Abderrahmane Derradji/242431370906/Groupe 2
Imad Eddine Aissaoui/242431370909/Groupe 2
Mohammed Dhiae eddinne saidani/242431370913/Groupe 2
