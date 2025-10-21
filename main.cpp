#include <iostream>
#include <vector>

using namespace std;

// Define our board size as a constant
// This makes the code cleaner than using '9' everywhere
#define N 9

/**
 * @brief Prints the 9x9 Sudoku grid in a readable format.
 * @param board The 9x9 Sudoku board.
 */
void printGrid(const vector<vector<int>>& board) {
    
    cout << "\n+-------+-------+-------+" << endl; // Top border
    
    for (int row = 0; row < N; ++row) {
        cout << "| "; // Left border
        
        for (int col = 0; col < N; ++col) {
            
            // Print the number (or a '.' if it's an empty cell)
            if (board[row][col] == 0) {
                cout << ". ";
            } else {
                cout << board[row][col] << " ";
            }
            
            // Print vertical separator after 3rd and 6th column
            if ((col + 1) % 3 == 0) {
                cout << "| ";
            }
        }
        cout << endl; // Newline at the end of the row

        // Print horizontal separator after 3rd and 6th row
        if ((row + 1) % 3 == 0) {
            cout << "+-------+-------+-------+" << endl;
        }
    }
}

/**
 * @brief Checks if it's safe to place a number in a given cell.
 * @param board The 9x9 Sudoku board.
 * @param row The row of the cell to check.
 * @param col The column of the cell to check.
 * @param num The number to check for safety.
 * @return true if the number can be placed, false otherwise.
 */
bool isSafe(const vector<vector<int>>& board, int row, int col, int num) {
    
    // 1. Check the row
    // Loop through all 9 columns in the current row
    for (int c = 0; c < N; ++c) {
        // If we find our number in this row, it's not safe
        if (board[row][c] == num) {
            return false;
        }
    }

    // 2. Check the column
    // Loop through all 9 rows in the current column
    for (int r = 0; r < N; ++r) {
        // If we find our number in this column, it's not safe
        if (board[r][col] == num) {
            return false;
        }
    }

    // 3. Check the 3x3 box
    // Find the top-left corner (start) of the box this cell is in
    int boxStartRow = row - (row % 3);
    int boxStartCol = col - (col % 3);

    // Loop through the 3 cells in the box's rows
    for (int r = 0; r < 3; ++r) {
        // Loop through the 3 cells in the box's columns
        for (int c = 0; c < 3; ++c) {
            // Check the cell at [box_start + r][box_start + c]
            if (board[boxStartRow + r][boxStartCol + c] == num) {
                return false;
            }
        }
    }

    // If we get through all three checks without returning false,
    // then the move is safe!
    return true;
}

/**
 * @brief Solves the Sudoku puzzle using backtracking.
 * @param board The 9x9 Sudoku board, passed by reference.
 * @return true if a solution is found, false otherwise.
 */
bool solveSudoku(vector<vector<int>>& board) {
    int row, col;

    // Step 1: Find an empty cell (a cell with 0)
    bool foundEmptyCell = false;
    for (row = 0; row < N; ++row) {
        for (col = 0; col < N; ++col) {
            if (board[row][col] == 0) {
                foundEmptyCell = true;
                break; // Stop the inner loop
            }
        }
        if (foundEmptyCell) {
            break; // Stop the outer loop
        }
    }

    // --- Base Case ---
    // Step 2: If we didn't find any empty cells, the puzzle is solved!
    if (!foundEmptyCell) {
        return true; // Puzzle is solved
    }

    // --- Recursive Step ---
    // Step 3: Try placing numbers 1 through 9 in the empty cell
    for (int num = 1; num <= 9; ++num) {
        
        // Step 4: Check if this number is "safe" to place
        if (isSafe(board, row, col, num)) {
            
            // Step 5: Place the number (Make the move)
            board[row][col] = num;

            // Step 6: Recursively call this function to solve the rest
            // If the rest of the puzzle can be solved...
            if (solveSudoku(board)) {
                return true; // We found a solution!
            }

            // Step 7: Backtrack!
            // If the recursive call returned false, it means our
            // choice of 'num' was wrong. We must undo the move
            // and try the next number in the loop.
            board[row][col] = 0;
        }
    }

    // Step 8: Trigger backtracking
    // If we've tried all 9 numbers and none of them worked,
    // this puzzle path is a dead end. Return false.
    return false;
}

int main() {
    // A sample Sudoku puzzle. 0 represents an empty cell.
    vector<vector<int>> board = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    cout << "--- Unsolved Sudoku ---" << endl;
    printGrid(board);
    
    if (solveSudoku(board)) {
        cout << "\n--- Solved Sudoku ---" << endl;
        printGrid(board);
    } else {
        cout << "\nNo solution exists for this puzzle." << endl;
    }
    return 0;
}