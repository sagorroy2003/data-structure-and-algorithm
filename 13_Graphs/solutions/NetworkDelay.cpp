/*
 * PROBLEM   : Network Delay Time
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/network-delay-time/
 * DIFFICULTY: Medium
 * PATTERN   : Dijkstra's Shortest Path Algorithm
 * TARGET    : 23 minutes
 *
 * Given a network of n nodes labeled 1 to n, and a list of travel times [u, v, w]
 * (message takes w time from u to v), send a signal from node k.
 * Return the minimum time for all nodes to receive the signal.
 * Return -1 if unreachable.
 *
 * Example: n = 4, times = [[2,1,1], [2,3,1], [3,4,1]], k = 2
 * From 2: 1 at time 1, 3 at time 1, 4 at time 2
 * All nodes reached by time 2.
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BELLMAN-FORD (Suboptimal for non-negative weights)
 * ───────────────────────────────────────────────────────────────
 * Relax all edges n-1 times to find shortest paths.
 * Works for negative weights but O(VE).
 * Not needed here since all weights positive.
 * Time: O(VE)
 * Space: O(V)
 */

/*
 * APPROACH 2: DIJKSTRA'S ALGORITHM (Optimal)
 * ───────────────────────────────────────────
 * Greedy algorithm for shortest paths in non-negative weighted graphs.
 *
 * Algorithm:
 * 1. Initialize distance[k] = 0, all others = ∞
 * 2. Use min-heap: extract node with smallest distance
 * 3. For each neighbor: if new path shorter, update and add to heap
 * 4. Repeat until heap empty
 *
 * Time: O((V + E) log V) with binary heap
 * Space: O(V + E) for adjacency list + distance array
 *
 * Key insight: Always processing closest unvisited node ensures
 * shortest paths (greedy choice works for non-negative weights).
 */

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // Build adjacency list: {neighbor, weight}
        vector<vector<pair<int, int>>> adj(n + 1);
        for (auto& edge : times) {
            int u = edge[0], v = edge[1], w = edge[2];
            adj[u].push_back({v, w});
        }

        // Distance array
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;

        // Min-heap: {distance, node}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, k});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            // Skip if we've already found shorter path
            if (d > dist[u]) continue;

            // Relax edges
            for (auto [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        // Find maximum distance (time for signal to reach all nodes)
        int maxDist = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) return -1;  // Unreachable
            maxDist = max(maxDist, dist[i]);
        }

        return maxDist;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<vector<int>> times1 = {{2, 1, 1}, {2, 3, 1}, {3, 4, 1}};
    cout << "Test 1: n=4, k=2: " << sol.networkDelayTime(times1, 4, 2) << " (expected 2)\n";

    // Test 2: Single node
    vector<vector<int>> times2 = {};
    cout << "Test 2: n=1, k=1: " << sol.networkDelayTime(times2, 1, 1) << " (expected 0)\n";

    // Test 3: Unreachable node
    vector<vector<int>> times3 = {{1, 2, 1}};
    cout << "Test 3: n=2, k=2 (can't reach 1): " << sol.networkDelayTime(times3, 2, 2) << " (expected -1)\n";

    // Test 4: Linear chain
    vector<vector<int>> times4 = {{1, 2, 1}, {2, 3, 2}};
    cout << "Test 4: n=3, k=1 (linear 1→2→3): " << sol.networkDelayTime(times4, 3, 1) << " (expected 3)\n";

    // Test 5: Multiple paths (choose shortest)
    vector<vector<int>> times5 = {{1, 2, 1}, {1, 2, 2}, {2, 3, 1}};
    cout << "Test 5: n=3, k=1: " << sol.networkDelayTime(times5, 3, 1) << " (expected 2)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: n = 4, times = [[2,1,1], [2,3,1], [3,4,1]], k = 2
 * Graph: 2→1 (1), 2→3 (1), 3→4 (1)
 *
 * Initialize:
 *   dist = [INF, INF, 0, INF, INF] (node 2 distance 0, others INF)
 *   pq = [(0, 2)]
 *
 * Iteration 1: Pop (0, 2)
 *   Process neighbors:
 *   2→1 (weight 1): dist[1] = min(INF, 0+1) = 1 → push (1, 1)
 *   2→3 (weight 1): dist[3] = min(INF, 0+1) = 1 → push (1, 3)
 *   pq = [(1, 1), (1, 3)]
 *   dist = [INF, 1, 0, 1, INF]
 *
 * Iteration 2: Pop (1, 1)
 *   dist[1] = 1 (no neighbors to relax)
 *   pq = [(1, 3)]
 *
 * Iteration 3: Pop (1, 3)
 *   Process neighbors:
 *   3→4 (weight 1): dist[4] = min(INF, 1+1) = 2 → push (2, 4)
 *   pq = [(2, 4)]
 *   dist = [INF, 1, 0, 1, 2]
 *
 * Iteration 4: Pop (2, 4)
 *   dist[4] = 2 (no neighbors)
 *   pq = []
 *
 * Loop exits. Find max distance among reachable nodes:
 *   max(1, 0, 1, 2) = 2 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Using 0-indexed vs 1-indexed: Problem uses 1-indexed nodes (1 to n)
 * 2. Not initializing source: dist[k] must be 0, not INF
 * 3. Skipping outdated entries: Not checking if `d > dist[u]` before processing
 * 4. Wrong heap order: Using max-heap instead of min-heap (processes farthest first!)
 * 5. Not handling unreachable: Forgetting to check for INT_MAX (unreachable nodes)
 *
 * Key insight: Dijkstra's greedy choice—always process closest unvisited node—
 * guarantees shortest paths in non-negative weighted graphs!
 */
