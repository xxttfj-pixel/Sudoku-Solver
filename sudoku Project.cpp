#include <iostream>
#include <vector>
using namespace std;

// Function to print the Sudoku board
void printBoard(int board[9][9]) {
    for (int i = 0; i < 9; i++) {
        // Print horizontal line every 3 rows
        if (i % 3 == 0) cout << "---------------------" << endl;
        for (int j = 0; j < 9; j++) {
            // Print vertical line every 3 columns
            if (j % 3 == 0) cout << "| ";
            cout << board[i][j] << " ";
        }
        cout << "|" << endl;
    }
    cout << "---------------------" << endl;
}

// Function to check if a number is valid in a position
bool isValid(int board[9][9], int row, int col, int num) {
    // Check the row
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num) return false;
    }
    // Check the column
    for (int i = 0; i < 9; i++) {
        if (board[i][col] == num) return false;
    }
    // Check the 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[startRow + i][startCol + j] == num) return false;
        }
    }
    return true;
}

// Function to solve the Sudoku using Backtracking
bool solve(int board[9][9]) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            // Find an empty cell
            if (board[row][col] == 0) {
                // Try numbers from 1 to 9
                for (int num = 1; num <= 9; num++) {
                    // If number is valid, place it
                    if (isValid(board, row, col, num)) {
                        board[row][col] = num;
                        // Try to solve the rest
                        if (solve(board)) return true;
                        // If not solved, backtrack and try next number
                        board[row][col] = 0;
                    }
                }
                return false; // No number works, go back
            }
        }
    }
    return true; // All cells are filled, solved
}

int main() {
    int board[9][9] = {
        {5,3,0, 0,7,0, 0,0,0},
        {6,0,0, 1,9,5, 0,0,0},
        {0,9,8, 0,0,0, 0,6,0},
        {8,0,0, 0,6,0, 0,0,3},
        {4,0,0, 8,0,3, 0,0,1},
        {7,0,0, 0,2,0, 0,0,6},
        {0,6,0, 0,0,0, 2,8,0},
        {0,0,0, 4,1,9, 0,0,5},
        {0,0,0, 0,8,0, 0,7,9}
    };

    cout << "Original Board:" << endl;
    printBoard(board);

    // Try to solve the board
    if (solve(board)) {
        cout << "Solved Board:" << endl;
        printBoard(board);
    }
    else {
        cout << "No solution exists." << endl;
    }

    return 0;
}