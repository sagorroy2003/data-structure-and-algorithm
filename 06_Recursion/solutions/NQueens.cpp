/*
 * PROBLEM   : N-Queens
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/n-queens/
 * DIFFICULTY: Hard
 * PATTERN   : Backtracking
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Place n queens on an n×n chessboard such that no two queens attack each other.
 * Return all distinct solutions.
 *
 * CONSTRAINTS:
 * - 1 <= n <= 9
 *
 * EDGE CASES:
 * - n = 1
 * - n = 2, 3 (no solution)
 * - n = 4 (multiple solutions)
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Try all permutations of columns and check validity.
// Time    : O(n! * n)
// Space   : O(n)
// Why bad : Generates many invalid configurations before checking.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
private:
    bool isSafe(const vector<int>& board, int row, int col, int n) {
        for (int prevRow = 0; prevRow < row; ++prevRow) {
            int prevCol = board[prevRow];
            if (prevCol == col || abs(prevRow - row) == abs(prevCol - col)) {
                return false;
            }
        }
        return true;
    }

    void solve(int row, int n, vector<int>& board, vector<vector<string>>& result) {
        if (row == n) {
            vector<string> solution(n, string(n, '.'));
            for (int i = 0; i < n; ++i) {
                solution[i][board[i]] = 'Q';
            }
            result.push_back(solution);
            return;
        }
        for (int col = 0; col < n; ++col) {
            if (isSafe(board, row, col, n)) {
                board[row] = col;
                solve(row + 1, n, board, result);
            }
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> result;
        vector<int> board(n, -1);
        solve(0, n, board, result);
        return result;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Backtracking with Pruning
// Idea    : Track used columns and diagonals; prune early if conflict found.
// Time    : O(n!)
// Space   : O(n)
// ─────────────────────────────────────────────
class Solution {
private:
    void solve(int row, int n, vector<int>& board,
               unordered_set<int>& usedCols,
               unordered_set<int>& usedDiag1,
               unordered_set<int>& usedDiag2,
               vector<vector<string>>& result) {
        if (row == n) {
            vector<string> solution(n, string(n, '.'));
            for (int i = 0; i < n; ++i) {
                solution[i][board[i]] = 'Q';
            }
            result.push_back(solution);
            return;
        }

        for (int col = 0; col < n; ++col) {
            int diag1 = row - col;
            int diag2 = row + col;

            if (usedCols.count(col) || usedDiag1.count(diag1) || usedDiag2.count(diag2)) {
                continue;
            }

            board[row] = col;
            usedCols.insert(col);
            usedDiag1.insert(diag1);
            usedDiag2.insert(diag2);

            solve(row + 1, n, board, usedCols, usedDiag1, usedDiag2, result);

            usedCols.erase(col);
            usedDiag1.erase(diag1);
            usedDiag2.erase(diag2);
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> result;
        vector<int> board(n);
        unordered_set<int> usedCols, usedDiag1, usedDiag2;
        solve(0, n, board, usedCols, usedDiag1, usedDiag2, result);
        return result;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: n = 1
    vector<vector<string>> result1 = sol.solveNQueens(1);
    assert(result1.size() == 1);

    // Test 2: n = 4
    vector<vector<string>> result4 = sol.solveNQueens(4);
    assert(result4.size() == 2);

    // Test 3: n = 2 (no solution)
    vector<vector<string>> result2 = sol.solveNQueens(2);
    assert(result2.empty());

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : n = 4
 * Step 1: Place queen in row 0, try columns 0-3
 * Step 2: For each column, place queen in row 1 if it doesn't conflict
 * Step 3: Track conflicts using column and diagonal sets
 * Step 4: Backtrack if no valid placement in a row
 * Output: 2 solutions
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I use backtracking to place queens row by row. I maintain sets of used
 *  columns and diagonals to check conflicts in O(1). When no valid position
 *  exists for a row, I backtrack and undo the previous placement."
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
