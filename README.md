# C++ Sudoku Solver

This is a command-line application written in C++ that can both solve and generate 9x9 Sudoku puzzles.

The solver uses a classic **recursive backtracking algorithm** to find a valid solution for any given puzzle. The generator works by first creating a fully solved grid and then "poking holes" by randomly removing numbers.

---

## Core Algorithm: Backtracking

The `solveSudoku` function works by following these steps:

1.  **Find:** Scan the grid for an empty cell (represented by `0`).
2.  **Base Case:** If no empty cells are found, the puzzle is solved, and the function returns `true`.
3.  **Recurse:** If an empty cell is found:
    * Try placing numbers `1` through `9`.
    * For each number, check if it's "safe" (not in the same row, column, or 3x3 box) using the `isSafe()` helper function.
    * If it's safe, **place the number** and **make a recursive call** to `solveSudoku()` to solve the rest of the board.
    * If the recursive call returns `true`, a solution was found, and we pass `true` up the chain.
    * If the recursive call returns `false` (a dead end), we **backtrack**: the move is undone (the cell is set back to `0`), and the loop tries the next number.

---

## How to Compile and Run

1.  Clone the repository.
2.  Navigate to the project directory.
3.  Compile the program using `g++`:

    ```bash
    g++ main.cpp -o sudoku_solver.exe
    ```

4.  Run the application:

    ```bash
    .\sudoku_solver.exe
    ```