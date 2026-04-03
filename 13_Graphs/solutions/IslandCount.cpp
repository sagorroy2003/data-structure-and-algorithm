/*
 * PROBLEM   : Number of Islands
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/number-of-islands/
 * DIFFICULTY: Easy
 * PATTERN   : DFS / Connected Components
 * TARGET    : 12 minutes
 *
 * Given an m x n 2D binary grid representing a map, where '1' = land and '0' = water,
 * return the number of islands. An island is formed by connecting adjacent lands
 * horizontally or vertically (not diagonally).
 *
 * Example:
 *   1 1 0 0 0
 *   1 1 0 0 0
 *   0 0 1 0 0
 *   0 0 0 1 1
 * Output: 3 (two separate 1-regions at top-left and center, one at bottom-right)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE (Double Counting)
 * ──────────────────────────────────────────
 * For each cell, if it's '1' and unvisited:
 * 1. Mark all connected '1's as visited (BFS/DFS)
 * 2. Increment island counter
 * This naturally counts each connected component once.
 * Time: O(m*n) — visit each cell once
 * Space: O(m*n) for visited array
 */

/*
 * APPROACH 2: DFS WITH GRID MODIFICATION (Space-Optimized)
 * ─────────────────────────────────────────────────────────
 * Instead of separate visited array, modify grid directly:
 * Change '1' to '0' as part of DFS (marks as visited).
 * Time: O(m*n)
 * Space: O(m*n) recursion stack (worst case: all land in one island)
 *
 * Tradeoff: Modifies input but saves extra space.
 */

class Solution {
private:
    int m, n;

    void dfs(vector<vector<char>>& grid, int r, int c) {
        // Base case: out of bounds or water
        if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == '0') {
            return;
        }

        // Mark as visited by changing to '0'
        grid[r][c] = '0';

        // Explore all 4 directions
        dfs(grid, r + 1, c);  // down
        dfs(grid, r - 1, c);  // up
        dfs(grid, r, c + 1);  // right
        dfs(grid, r, c - 1);  // left
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        m = grid.size();
        n = grid[0].size();
        int count = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    dfs(grid, i, j);
                    count++;
                }
            }
        }

        return count;
    }
};

/*
 * ALTERNATIVE APPROACH 3: BFS WITH QUEUE
 * ──────────────────────────────────────
 * Use queue instead of recursion for iterative traversal.
 * Time: O(m*n), Space: O(min(m,n)) for queue
 * Better cache locality for large grids.
 */

class SolutionBFS {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int count = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    grid[i][j] = '0';  // Mark as visited

                    while (!q.empty()) {
                        auto [r, c] = q.front();
                        q.pop();

                        // Explore 4 directions
                        vector<pair<int, int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
                        for (auto [dr, dc] : dirs) {
                            int nr = r + dr, nc = c + dc;
                            if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == '1') {
                                grid[nr][nc] = '0';  // Mark as visited
                                q.push({nr, nc});
                            }
                        }
                    }
                    count++;
                }
            }
        }

        return count;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Standard example
    vector<vector<char>> grid1 = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}
    };
    cout << "Test 1: " << sol.numIslands(grid1) << " (expected 3)\n";

    // Test 2: Single island
    vector<vector<char>> grid2 = {
        {'1', '1'},
        {'1', '1'}
    };
    cout << "Test 2: " << sol.numIslands(grid2) << " (expected 1)\n";

    // Test 3: No islands
    vector<vector<char>> grid3 = {
        {'0', '0'},
        {'0', '0'}
    };
    cout << "Test 3: " << sol.numIslands(grid3) << " (expected 0)\n";

    // Test 4: Diagonal is separate islands
    vector<vector<char>> grid4 = {
        {'1', '0', '1'},
        {'0', '1', '0'},
        {'1', '0', '1'}
    };
    cout << "Test 4: " << sol.numIslands(grid4) << " (expected 5)\n";

    // Test 5: Single cell
    vector<vector<char>> grid5 = {{'1'}};
    cout << "Test 5: " << sol.numIslands(grid5) << " (expected 1)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Grid:
 *   1 1 0
 *   1 0 1
 *   0 0 1
 *
 * Iteration:
 * (0,0): grid[0][0]='1' → dfs(0,0) → mark as island
 *   dfs marks: (0,0)→'0', (0,1)→'0', (1,0)→'0'
 *   Grid becomes:
 *   0 0 0
 *   0 0 1
 *   0 0 1
 *   count = 1
 *
 * (0,1): grid[0][1]='0', skip
 * (0,2): grid[0][2]='0', skip
 * (1,0): grid[1][0]='0', skip
 * (1,1): grid[1][1]='0', skip
 * (1,2): grid[1][2]='1' → dfs(1,2) → mark as island
 *   dfs marks: (1,2)→'0', (2,2)→'0'
 *   Grid becomes:
 *   0 0 0
 *   0 0 0
 *   0 0 0
 *   count = 2
 *
 * (2,0), (2,1): both '0', skip
 * (2,2): grid[2][2]='0' (already marked), skip
 *
 * Result: 2 islands ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong direction vectors: Only checking right/down (misses left/up connections)
 * 2. Not marking as visited: Revisiting cells, infinite loops on cyclic structures
 * 3. Boundary check order: Checking [r][c] before verifying r,c in bounds (crash!)
 * 4. Modifying grid during iteration: If not careful with nested loops
 * 5. Off-by-one: Using m-1 or n-1 incorrectly in boundary checks
 *
 * Key insight: Any connected component enumeration problem maps to graph traversal.
 * DFS finds all connected '1's from starting point in one pass!
 */
