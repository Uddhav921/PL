#include <iostream>
using namespace std;

#define N 4

// Check if placing num at grid[row][col] is valid
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Row check
    for (int x = 0; x < N; x++)
        if (grid[row][x] == num) return false;

    // Column check
    for (int x = 0; x < N; x++)
        if (grid[x][col] == num) return false;

    // 2x2 box check
    int startRow = row - row % 2;
    int startCol = col - col % 2;

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            if (grid[startRow + i][startCol + j] == num) return false;

    return true;
}

// Backtracking solver
bool solveSudoku(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {

            if (grid[row][col] == 0) {   // empty
                for (int num = 1; num <= 4; num++) {

                    if (isSafe(grid, row, col, num)) {
                        grid[row][col] = num;

                        if (solveSudoku(grid)) return true;

                        grid[row][col] = 0; // backtrack
                    }
                }
                return false;
            }
        }
    }
    return true; // completed
}

// Print puzzle
void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << grid[i][j] << " ";
        cout << endl;
    }
}

int main() {
    int grid[N][N];

    cout << "Enter 4x4 Sudoku (0 for empty):\n";
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> grid[i][j];

    if (solveSudoku(grid)) {
        cout << "\nSolved 2x2 Sudoku (4×4):\n";
        printGrid(grid);
    }
    else {
        cout << "No solution exists.\n";
    }

    return 0;
}


/*
---------------- SAMPLE INPUT ----------------
0 2 0 4
0 0 2 0
1 0 0 0
0 3 0 0

---------------- OUTPUT ----------------
Solved 2x2 Sudoku (4×4):
3 2 1 4
4 1 2 3
1 4 3 2
2 3 4 1
------------------------------------------------
*/
