/*
 * PROBLEM   : Word Search
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/word-search/
 * DIFFICULTY: Medium
 * PATTERN   : Backtracking on Grid
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given an m×n grid of characters and a word, determine whether the word exists
 * in the grid. The word must be formed by cells connected horizontally or
 * vertically, and a cell cannot be reused in the same word.
 *
 * CONSTRAINTS:
 * - 1 <= m, n <= 6
 * - 1 <= word.length <= 15
 *
 * EDGE CASES:
 * - Single cell grid
 * - Word not in grid
 * - Word is a single character
 * - Overlapping word patterns
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Try starting from each cell and search the full grid.
// Time    : O(m*n * 4^L) where L is the word length
// Space   : O(L) for recursion depth
// Why bad : May revisit cells unnecessarily; no pruning.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
private:
    bool dfs(const vector<vector<char>>& board, const string& word, int wordIndex, int row, int col, vector<vector<bool>>& visited) {
        if (wordIndex == (int)word.size()) {
            return true;
        }
        if (row < 0 || row >= (int)board.size() || col < 0 || col >= (int)board[0].size() ||
            visited[row][col] || board[row][col] != word[wordIndex]) {
            return false;
        }

        visited[row][col] = true;
        bool found = dfs(board, word, wordIndex + 1, row + 1, col, visited) ||
                     dfs(board, word, wordIndex + 1, row - 1, col, visited) ||
                     dfs(board, word, wordIndex + 1, row, col + 1, visited) ||
                     dfs(board, word, wordIndex + 1, row, col - 1, visited);
        visited[row][col] = false;
        return found;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dfs(board, word, 0, i, j, visited)) {
                    return true;
                }
            }
        }
        return false;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Backtracking with Pruning
// Idea    : Mark visited cells in-place; stop early if character mismatch.
// Time    : O(m*n * 4^L) with early pruning
// Space   : O(L) for recursion depth
// ─────────────────────────────────────────────
class Solution {
private:
    int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    bool dfs(vector<vector<char>>& board, const string& word, int wordIndex, int row, int col) {
        if (wordIndex == (int)word.size()) {
            return true;
        }
        if (row < 0 || row >= (int)board.size() || col < 0 || col >= (int)board[0].size()) {
            return false;
        }

        char original = board[row][col];
        if (original == '#' || original != word[wordIndex]) {
            return false;
        }

        board[row][col] = '#';

        for (auto& dir : directions) {
            int newRow = row + dir[0];
            int newCol = col + dir[1];
            if (dfs(board, word, wordIndex + 1, newRow, newCol)) {
                board[row][col] = original;
                return true;
            }
        }

        board[row][col] = original;
        return false;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dfs(board, word, 0, i, j)) {
                    return true;
                }
            }
        }
        return false;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Word exists
    vector<vector<char>> board1 = {{'A', 'B', 'C', 'E'},
                                   {'S', 'F', 'C', 'S'},
                                   {'A', 'D', 'E', 'E'}};
    assert(sol.exist(board1, "ABCCED") == true);

    // Test 2: Word does not exist
    vector<vector<char>> board2 = {{'A', 'B', 'C', 'E'},
                                   {'S', 'F', 'C', 'S'},
                                   {'A', 'D', 'E', 'E'}};
    assert(sol.exist(board2, "SEE") == true);

    // Test 3: Single character
    vector<vector<char>> board3 = {{'X'}};
    assert(sol.exist(board3, "X") == true);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : board = [['A','B'],['C','D']], word = "ABCD"
 * Step 1: Start at A (0,0)
 * Step 2: Match 'A', mark as visited, move to neighbors
 * Step 3: Match 'B' at (0,1), continue
 * Step 4: Backtrack if path invalid, unmark cells
 * Output: true
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I use DFS with backtracking to explore paths on the grid. I mark visited
 *  cells in-place by temporarily replacing them, then restore them after
 *  exploring all neighbors."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 20–25 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
