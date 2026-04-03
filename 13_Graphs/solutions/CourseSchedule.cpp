/*
 * PROBLEM   : Course Schedule
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/course-schedule/
 * DIFFICULTY: Medium
 * PATTERN   : Topological Sort / Cycle Detection in Directed Graph
 * TARGET    : 21 minutes
 *
 * Given n courses and a list of prerequisites [a, b] (take b before a),
 * determine if you can finish all n courses.
 * Return true if possible, false if there's a circular dependency.
 *
 * Example 1: n = 2, prerequisites = [[1,0]]
 * Can take 0, then 1. Return true.
 *
 * Example 2: n = 2, prerequisites = [[1,0], [0,1]]
 * Circular: 1→0→1. Return false.
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: KAHN'S ALGORITHM (BFS-based Topological Sort)
 * ──────────────────────────────────────────────────────────
 * Key insight: Topological sort exists iff DAG (no cycles).
 *
 * Algorithm:
 * 1. Compute in-degree for each vertex
 * 2. Add all 0-in-degree vertices to queue
 * 3. For each vertex: reduce in-degree of neighbors
 *    - If neighbor becomes 0-degree, add to queue
 * 4. If |processed| == n, DAG exists (return true)
 *    Else, cycle exists (return false)
 *
 * Time: O(V + E) — process each vertex/edge once
 * Space: O(V + E) — adjacency list + queue
 *
 * Why it works: In a DAG, every vertex has at least one 0-in-degree
 * representative. Cycles prevent processing all vertices.
 */

class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // Build adjacency list and compute in-degrees
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);

        for (auto& prereq : prerequisites) {
            int course = prereq[0];
            int prereqCourse = prereq[1];
            adj[prereqCourse].push_back(course);  // prereq → course
            inDegree[course]++;
        }

        // Kahn's Algorithm: topological sort
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        int processedCount = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            processedCount++;

            // Reduce in-degree of neighbors
            for (int v : adj[u]) {
                inDegree[v]--;
                if (inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        // If all courses processed, no cycle (DAG)
        return processedCount == numCourses;
    }
};

/*
 * ALTERNATIVE APPROACH 2: DFS-based Cycle Detection
 * ──────────────────────────────────────────────────
 * Use DFS with color marking:
 * - 0 (white): unvisited
 * - 1 (gray): in current DFS path
 * - 2 (black): fully processed
 *
 * If we encounter gray node, cycle detected.
 * Time: O(V + E)
 * Space: O(V) for recursion + colors
 */

class SolutionDFS {
private:
    bool hasCycle = false;

    void dfs(int u, vector<vector<int>>& adj, vector<int>& color) {
        color[u] = 1;  // Mark as in-progress (gray)

        for (int v : adj[u]) {
            if (color[v] == 1) {
                // Back edge: cycle detected
                hasCycle = true;
                return;
            }
            if (color[v] == 0) {
                dfs(v, adj, color);
            }
        }

        color[u] = 2;  // Mark as done (black)
    }

public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& prereq : prerequisites) {
            adj[prereq[1]].push_back(prereq[0]);
        }

        vector<int> color(numCourses, 0);
        for (int i = 0; i < numCourses; i++) {
            if (color[i] == 0) {
                dfs(i, adj, color);
                if (hasCycle) return false;
            }
        }

        return true;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;
    SolutionDFS solDFS;

    // Test 1: Linear dependency (no cycle)
    vector<vector<int>> prereqs1 = {{1, 0}};
    cout << "Test 1 (Kahn): n=2, [[1,0]]: " << (sol.canFinish(2, prereqs1) ? "true" : "false") << " (expected true)\n";
    cout << "Test 1 (DFS):  " << (solDFS.canFinish(2, prereqs1) ? "true" : "false") << " (expected true)\n";

    // Test 2: Circular dependency
    vector<vector<int>> prereqs2 = {{1, 0}, {0, 1}};
    cout << "Test 2: n=2, [[1,0],[0,1]]: " << (sol.canFinish(2, prereqs2) ? "true" : "false") << " (expected false)\n";

    // Test 3: No prerequisites
    vector<vector<int>> prereqs3 = {};
    cout << "Test 3: n=3, []: " << (sol.canFinish(3, prereqs3) ? "true" : "false") << " (expected true)\n";

    // Test 4: Complex DAG
    vector<vector<int>> prereqs4 = {{1, 0}, {2, 1}, {3, 2}};
    cout << "Test 4: n=4, [[1,0],[2,1],[3,2]]: " << (sol.canFinish(4, prereqs4) ? "true" : "false") << " (expected true)\n";

    // Test 5: Two cycles
    vector<vector<int>> prereqs5 = {{1, 0}, {2, 1}, {3, 2}, {0, 3}};
    cout << "Test 5: n=4, [[1,0],[2,1],[3,2],[0,3]]: " << (sol.canFinish(4, prereqs5) ? "true" : "false") << " (expected false)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE (Kahn's Algorithm)
 * ──────────────────────────────────────
 * Input: n = 3, prerequisites = [[1,0], [2,1]]
 * Graph: 0 → 1 → 2 (linear, no cycle)
 *
 * Build adjacency list:
 *   adj[0] = [1]
 *   adj[1] = [2]
 *   adj[2] = []
 *
 * In-degrees:
 *   inDegree = [0, 1, 1]
 *
 * Kahn's Algorithm:
 * Initialize: q = [0] (only 0 has in-degree 0)
 *
 * Iteration 1: Pop 0, processedCount = 1
 *   Neighbors: [1]
 *   inDegree[1]-- → inDegree[1] = 0 → q.push(1)
 *   q = [1]
 *
 * Iteration 2: Pop 1, processedCount = 2
 *   Neighbors: [2]
 *   inDegree[2]-- → inDegree[2] = 0 → q.push(2)
 *   q = [2]
 *
 * Iteration 3: Pop 2, processedCount = 3
 *   Neighbors: []
 *   q = []
 *
 * Loop exits. processedCount (3) == n (3) → Return true ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong edge direction: Building 0→1 instead of 0→1 from [1,0]
 *    (Misinterpreting [a,b] as "a before b" vs "b before a")
 * 2. Not building adjacency list: Only counting in-degrees, missing edges
 * 3. Not processing all vertices: Starting only from course 0
 * 4. Comparing wrong count: Using size() instead of == numCourses
 * 5. DFS color bug: Not marking vertices as black (could revisit unnecessarily)
 *
 * Key insight: Topological sort existence ≡ DAG.
 * Kahn's algorithm efficiently detects cycles via in-degree reduction!
 */
