#include <iostream>
using namespace std;

// Function to check if placing a queen at (row, col) is safe
bool isSafe(string **board, int row, int col, int n) {
    // Check column above
    for (int i = 0; i < row; i++)
        if (board[i][col] == "Q")
            return false;

    // Check upper-left diagonal
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--)
        if (board[i][j] == "Q")
            return false;

    // Check upper-right diagonal
    for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++)
        if (board[i][j] == "Q")
            return false;

    return true;
}

// Recursive function to solve N-Queens
void SolveNQueens(string **board, int row, int n) {
    if (row == n) {
        // Solution found, print the board
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << board[i][j] << " ";
            cout << endl;
        }
        cout << endl;
        return;
    }

    // Try placing a queen in each column of the current row
    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col, n)) {
            board[row][col] = "Q";   // Place queen
            SolveNQueens(board, row + 1, n); // Recurse to next row
            board[row][col] = ".";   // Backtrack
        }
    }
}

int main() {
    int n;
    cout << "Enter N for N-Queens: ";
    cin >> n;

    // Dynamically allocate board
    string **board = new string*[n];
    for (int i = 0; i < n; i++) {
        board[i] = new string[n];
        for (int j = 0; j < n; j++)
            board[i][j] = "."; // Initialize empty board
    }

    cout << "\nAll possible solutions:\n\n";
    SolveNQueens(board, 0, n);

    // Free memory
    for (int i = 0; i < n; i++)
        delete[] board[i];
    delete[] board;

    return 0;
}
