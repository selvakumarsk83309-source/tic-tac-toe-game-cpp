# Tic-Tac-Toe Game (C++)

A classic two-player Tic-Tac-Toe game developed using C++ with a 3x3 board, turn-based gameplay, and automatic win detection.

## Features

- **Two-Player Gameplay**: Player 1 uses `X` and Player 2 uses `O`
- **Clear 3x3 Board Display**: Shows numbered positions `1`–`9` for easy move selection
- **Full Win & Draw Detection**: Checks all 8 winning combinations (3 rows, 3 columns, 2 diagonals) as well as draw conditions
- **Strict Input Validation**: Rejects invalid characters, out-of-range positions (`< 1` or `> 9`), and already-occupied cells without crashing or skipping turns
- **Replay Support**: Allows playing multiple rounds until players choose to exit
- **Beginner-Friendly Code**: Written with standard 2D arrays, modular functions, loops, conditionals, and clear comments

## Project Structure

```text
tic-tac-toe-game-cpp/
├── main.cpp       # Main C++ source code
├── README.md      # Project documentation
├── .gitignore     # Ignores compiled executables and IDE/OS artifacts
└── LICENSE        # MIT License
```

## Prerequisites

- A C++ compiler such as `g++` (GCC / MinGW-w64) supporting C++17 or newer

## Build & Run

Compile the program with `g++`:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp -o tic_tac_toe
```

Run the executable:

- **Windows (PowerShell / CMD)**:
  ```powershell
  .\tic_tac_toe.exe
  ```
- **Linux / macOS**:
  ```bash
  ./tic_tac_toe
  ```

## Example Gameplay

```text
========================================
        Two-Player Tic-Tac-Toe          
========================================
Player 1: X   |   Player 2: O

  1 | 2 | 3
 ---+---+---
  4 | 5 | 6
 ---+---+---
  7 | 8 | 9

Player 1 (X), enter position (1-9): 5
```

## License

This project is licensed under the [MIT License](LICENSE).
