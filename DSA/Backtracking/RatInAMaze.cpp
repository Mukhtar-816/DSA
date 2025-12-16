#include <iostream>
using namespace std;

// Check if the cell (x, y) is safe
bool isSafe(int **maze, int **sol, int x, int y, int n) {
    return (x >= 0 && x < n && y >= 0 && y < n && maze[x][y] == 1 && sol[x][y] == 0);
}

// Recursive function to solve the maze
bool solveMazeAllPaths(int **maze, int **sol, int x, int y, int n) {
    // Destination reached
    if (x == n - 1 && y == n - 1) {
        sol[x][y] = 1;

        // Print the solution
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << sol[i][j] << " ";
            cout << endl;
        }
        cout << endl;

        sol[x][y] = 0; // Backtrack for other paths
        return true;
    }

    if (isSafe(maze, sol, x, y, n)) {
        sol[x][y] = 1;

        // Move in all four directions
        solveMazeAllPaths(maze, sol, x + 1, y, n); // Down
        solveMazeAllPaths(maze, sol, x, y + 1, n); // Right
        solveMazeAllPaths(maze, sol, x - 1, y, n); // Up
        solveMazeAllPaths(maze, sol, x, y - 1, n); // Left

        sol[x][y] = 0; // Backtrack
    }

    return false;
}

int main() {
    int n;
    cout << "Enter maze size n: ";
    cin >> n;

    // Dynamically allocate maze and solution arrays
    int **maze = new int*[n];
    int **sol = new int*[n];
    for (int i = 0; i < n; i++) {
        maze[i] = new int[n];
        sol[i] = new int[n];
        for (int j = 0; j < n; j++)
            sol[i][j] = 0; // initialize solution array
    }

    cout << "Enter maze cells (1 = open, 0 = blocked):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> maze[i][j];

    cout << "\nAll possible paths from top-left to bottom-right:\n\n";
    if (!solveMazeAllPaths(maze, sol, 0, 0, n))
        cout << "No path exists\n";

    // Free dynamically allocated memory
    for (int i = 0; i < n; i++) {
        delete[] maze[i];
        delete[] sol[i];
    }
    delete[] maze;
    delete[] sol;

    return 0;
}
