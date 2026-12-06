#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

// Function prototypes
void resetBoard(char board[3][3]);
void displayBoard(const char board[3][3]);
int getValidMove(const char board[3][3], int currentPlayer, char symbol);
bool checkWin(const char board[3][3], char symbol);
bool isBoardFull(const char board[3][3]);
bool askPlayAgain(bool& playAgain);
bool playSingleGame();

int main() {
    std::cout << "========================================\n";
    std::cout << "        Two-Player Tic-Tac-Toe          \n";
    std::cout << "========================================\n";
    std::cout << "Player 1: X   |   Player 2: O\n";

    bool keepPlaying = true;
    while (keepPlaying) {
        // Run one full round; returns false if the input stream closes (EOF)
        if (!playSingleGame()) {
            std::cout << "\nInput stream closed. Exiting game.\n";
            break;
        }
        if (!askPlayAgain(keepPlaying)) {
            std::cout << "\nInput stream closed. Exiting game.\n";
            break;
        }
    }

    std::cout << "\nThanks for playing Tic-Tac-Toe! Goodbye!\n";
    return 0;
}

// Initializes the 3x3 board with positions '1' through '9'
void resetBoard(char board[3][3]) {
    char cell = '1';
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            board[row][col] = cell++;
        }
    }
}

// Displays the current 3x3 game board
void displayBoard(const char board[3][3]) {
    std::cout << "\n";
    for (int row = 0; row < 3; ++row) {
        std::cout << "  " << board[row][0] << " | " << board[row][1] << " | " << board[row][2] << "\n";
        if (row < 2) {
            std::cout << " ---+---+---\n";
        }
    }
    std::cout << "\n";
}

// Prompts and validates a move (1-9) on an unoccupied cell; returns -1 on EOF
int getValidMove(const char board[3][3], int currentPlayer, char symbol) {
    std::string line;

    while (true) {
        std::cout << "Player " << currentPlayer << " (" << symbol
                  << "), enter position (1-9): ";
        if (!std::getline(std::cin, line)) {
            return -1;
        }

        std::istringstream iss(line);
        int pos = 0;
        char extra = '\0';

        // Reject empty input, non-numeric text, or trailing garbage (e.g., "1abc")
        if (!(iss >> pos) || (iss >> extra)) {
            std::cout << "Invalid input! Please enter a number from 1 to 9.\n";
            continue;
        }

        // Validate range 1-9
        if (pos < 1 || pos > 9) {
            std::cout << "Out of range! Please choose a position between 1 and 9.\n";
            continue;
        }

        // Convert position (1-9) to 0-based row and column indices
        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;

        // Reject already occupied cells
        if (board[row][col] == 'X' || board[row][col] == 'O') {
            std::cout << "Position " << pos << " is already occupied! Choose another cell.\n";
            continue;
        }

        return pos;
    }
}

// Checks all 8 winning combinations: 3 rows, 3 columns, and 2 diagonals
bool checkWin(const char board[3][3], char symbol) {
    // Check 3 rows
    for (int row = 0; row < 3; ++row) {
        if (board[row][0] == symbol &&
            board[row][1] == symbol &&
            board[row][2] == symbol) {
            return true;
        }
    }

    // Check 3 columns
    for (int col = 0; col < 3; ++col) {
        if (board[0][col] == symbol &&
            board[1][col] == symbol &&
            board[2][col] == symbol) {
            return true;
        }
    }

    // Check main diagonal (top-left to bottom-right)
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    // Check anti-diagonal (top-right to bottom-left)
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    return false;
}

// Returns true when all 9 cells have been filled with 'X' or 'O'
bool isBoardFull(const char board[3][3]) {
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (board[row][col] != 'X' && board[row][col] != 'O') {
                return false;
            }
        }
    }
    return true;
}

// Prompts players to play again (y/n); returns false on EOF
bool askPlayAgain(bool& playAgain) {
    std::string line;

    while (true) {
        std::cout << "Do you want to play again? (y/n): ";
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::istringstream iss(line);
        std::string response;
        char extra = '\0';

        if (!(iss >> response) || (iss >> extra)) {
            std::cout << "Invalid choice! Please enter 'y' or 'n'.\n";
            continue;
        }

        for (char& ch : response) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }

        if (response == "y" || response == "yes") {
            playAgain = true;
            return true;
        }
        if (response == "n" || response == "no") {
            playAgain = false;
            return true;
        }

        std::cout << "Invalid choice! Please enter 'y' or 'n'.\n";
    }
}

// Plays one complete round of Tic-Tac-Toe; returns false on EOF
bool playSingleGame() {
    char board[3][3];
    resetBoard(board);

    int currentPlayer = 1;
    char currentSymbol = 'X';

    while (true) {
        displayBoard(board);

        int pos = getValidMove(board, currentPlayer, currentSymbol);
        if (pos == -1) {
            return false;
        }

        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;
        board[row][col] = currentSymbol;

        if (checkWin(board, currentSymbol)) {
            displayBoard(board);
            std::cout << "Congratulations! Player " << currentPlayer
                      << " (" << currentSymbol << ") wins!\n\n";
            return true;
        }

        if (isBoardFull(board)) {
            displayBoard(board);
            std::cout << "It's a draw! Well played by both players.\n\n";
            return true;
        }

        // Alternate turns only after a valid move
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
        currentSymbol = (currentPlayer == 1) ? 'X' : 'O';
    }
}
