# 🟩 Wordle Game & Solver (C)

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

