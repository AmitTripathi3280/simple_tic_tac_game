#include <iostream>
#include <array>

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

void displayBoard() {
    std::cout << "\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << " \n";
        if (i < 2) std::cout << "-----------\n";
    }
    std::cout << "\n";
}

bool isValidMove(int row, int col) {
    return row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] != 'X' && board[row][col] != 'O';
}

void makeMove(int row, int col, char player) {
    board[row][col] = player;
}

bool checkWin(char player) {
    // Rows, columns, diagonals
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return true;
        }
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return true;
    }
    return false;
}

bool isTie() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] != 'X' && board[i][j] != 'O') return false;
        }
    }
    return true;
}

int main() {
    char currentPlayer = 'X';
    int row, col;

    while (true) {
        displayBoard();
        std::cout << "Player " << currentPlayer << ", enter row (0-2) and col (0-2): ";
        std::cin >> row >> col;

        if (isValidMove(row, col)) {
            makeMove(row, col, currentPlayer);
            if (checkWin(currentPlayer)) {
                displayBoard();
                std::cout << "Player " << currentPlayer << " wins!\n";
                break;
            }
            if (isTie()) {
                displayBoard();
                std::cout << "It's a tie!\n";
                break;
            }
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        } else {
            std::cout << "Invalid move! Try again.\n";
        }
    }
    return 0;
}
