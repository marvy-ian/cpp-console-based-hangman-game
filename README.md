# C++ Hangman Game

A terminal-based Hangman game written in C++ that combines classic word guessing with programming-themed learning. Players can enjoy multiple game modes, use hints, track their score, and learn programming terms through built-in definitions.

## Features

- Single Player mode
- Multiplayer mode
- Custom Word mode
- Programming-themed word categories
- Hint system
- Score tracking
- ASCII Hangman animation
- Used and remaining letter tracking
- Randomized word selection
- Word definitions after each game
- Input validation

## Categories

- Programming Concepts
- Data Types
- C++ Keywords

## Requirements

- C++11 or later
- Any C++ compiler
  - g++
  - MinGW
  - MSVC

## Compilation

Using g++:

```bash
g++ main.cpp -o hangman
```

## Run

```bash
./hangman
```

On Windows:

```bash
hangman.exe
```

## Project Structure

```
.
├── main.cpp
├── README.md
└── CONTRIBUTING.md
```

## How to Play

1. Launch the game.
2. Choose a game mode.
3. Select a category if playing Single Player.
4. Guess one letter at a time.
5. Use `!` to reveal a letter using a hint.
6. Guess the complete word before running out of attempts.

## Future Improvements

- Difficulty levels
- Save high scores
- Larger word database
- Colored terminal output
- Timed game mode
- File-based custom word storage

## License

This project is available for educational and personal use.