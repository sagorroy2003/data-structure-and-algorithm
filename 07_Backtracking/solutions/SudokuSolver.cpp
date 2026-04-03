/*
 * PROBLEM   : Sudoku Solver
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/sudoku-solver/
 * DIFFICULTY: Hard
 * PATTERN   : Constraint Backtracking
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Write a program that solves a Sudoku puzzle using backtracking. The board
 * is a 9×9 grid with some cells filled and others empty (represented by '.').
 *
 * CONSTRAINTS:
 * - The board is always a valid 9×9 Sudoku with exactly one solution
 *
 * EDGE CASES:
 * - Minimal clues (hard puzzles)
 * - Most cells already filled
 * - Constraint propagation needed
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Try all values 1-9 at each empty cell without constraint tracking.
// Time    : O(9^(81-k)) where k is number of filled cells
// Space   : O(81)
// Why bad : Explores many invalid branches; very inefficient.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
private:
    bool isValid(const vector<vector<char>>& board, int row, int col, char digit) {
        for (int i = 0; i < 9; ++i) {
            if (board[row][i] == digit) return false;
            if (board[i][col] == digit) return false;
            if (board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == digit) return false;
        }
        return true;
    }

    bool solve(vector<vector<char>>& board) {
        for (int row = 0; row < 9; ++row) {
            for (int col = 0; col < 9; ++col) {
                if (board[row][col] == '.') {
                    for (char digit = '1'; digit <= '9'; ++digit) {
                        if (isValid(board, row, col, digit)) {
                            board[row][col] = digit;
                            if (solve(board)) return true;
                            board[row][col] = '.';
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        solve(board);
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Backtracking with Constraint Sets
// Idea    : Pre-compute available digits for each cell using row, col, box sets.
// Time    : O(9 * 9 * 9) with pruning in practice
// Space   : O(81)
// ─────────────────────────────────────────────
class Solution {
private:
    vector<unordered_set<char>> rows, cols, boxes;

    bool isValid(int row, int col, char digit) {
        int boxIndex = (row / 3) * 3 + col / 3;
        return rows[row].find(digit) == rows[row].end() &&
               cols[col].find(digit) == cols[col].end() &&
               boxes[boxIndex].find(digit) == boxes[boxIndex].end();
    }

    bool solve(vector<vector<char>>& board, int cellIndex) {
        if (cellIndex == 81) {
            return true;
        }

        int row = cellIndex / 9;
        int col = cellIndex % 9;

        if (board[row][col] != '.') {
            return solve(board, cellIndex + 1);
        }

        for (char digit = '1'; digit <= '9'; ++digit) {
            if (isValid(row, col, digit)) {
                board[row][col] = digit;
                int boxIndex = (row / 3) * 3 + col / 3;
                rows[row].insert(digit);
                cols[col].insert(digit);
                boxes[boxIndex].insert(digit);

                if (solve(board, cellIndex + 1)) {
                    return true;
                }

                rows[row].erase(digit);
                cols[col].erase(digit);
                boxes[boxIndex].erase(digit);
                board[row][col] = '.';
            }
        }
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        rows.resize(9);
        cols.resize(9);
        boxes.resize(9);

        for (int row = 0; row < 9; ++row) {
            for (int col = 0; col < 9; ++col) {
                if (board[row][col] != '.') {
                    char digit = board[row][col];
                    int boxIndex = (row / 3) * 3 + col / 3;
                    rows[row].insert(digit);
                    cols[col].insert(digit);
                    boxes[boxIndex].insert(digit);
                }
            }
        }

        solve(board, 0);
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Standard Sudoku puzzle (minimal test since full puzzle is large)
    vector<vector<char>> board = {
        {'5', '3', '.', '.', '7', '.', '.', '.', '.'},
        {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
        {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
        {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
        {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'}
    };
    sol.solveSudoku(board);
    assert(board[0][0] == '5');

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : Partially filled 9×9 Sudoku board
 * Step 1: Scan cells row by row, find first empty cell
 * Step 2: Try digits 1-9, checking row/column/box constraints
 * Step 3: Place valid digit and recurse to next empty cell
 * Step 4: If dead end reached, backtrack and try next digit
 * Output: Completely filled valid Sudoku board
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I use backtracking with constraint tracking. For each empty cell, I try
 *  digits 1-9, checking three constraints: row, column, and 3×3 box. I only
 *  place a digit if it's valid, then recurse. On failure, I backtrack."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 35–45 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
