/*
 * PROBLEM   : Course Schedule II
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/course-schedule-ii/
 * DIFFICULTY: Medium
 * PATTERN   : Graph + Topological Sort (Kahn's Algorithm)
 * TARGET    : 24 minutes
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: DFS cycle detection + postorder (also valid)
 * APPROACH 2: Kahn's algorithm (implemented)
 *
 * Build directed graph prereq -> course.
 * Maintain indegree for each node.
 * Start with all indegree=0 nodes in queue.
 * Pop, append to answer, reduce indegree of neighbors.
 *
 * If answer size < numCourses => cycle exists, return empty.
 *
 * Time : O(V + E)
 * Space: O(V + E)
 */

class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> g(numCourses);
        vector<int> indeg(numCourses, 0);

        for (const auto& p : prerequisites) {
            int course = p[0];
            int pre = p[1];
            g[pre].push_back(course);
            indeg[course]++;
        }

        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (indeg[i] == 0) q.push(i);
        }

        vector<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : g[u]) {
                indeg[v]--;
                if (indeg[v] == 0) q.push(v);
            }
        }

        if ((int)order.size() != numCourses) return {};
        return order;
    }
};

int main() {
    Solution sol;

    {
        int n = 2;
        vector<vector<int>> p = {{1, 0}};
        auto ans = sol.findOrder(n, p);
        cout << "Test 1 size: " << ans.size() << " (expected 2)\n";
    }

    {
        int n = 4;
        vector<vector<int>> p = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
        auto ans = sol.findOrder(n, p);
        cout << "Test 2 size: " << ans.size() << " (expected 4)\n";
    }

    {
        int n = 2;
        vector<vector<int>> p = {{0, 1}, {1, 0}};
        auto ans = sol.findOrder(n, p);
        cout << "Test 3 size: " << ans.size() << " (expected 0)\n";
    }

    {
        int n = 1;
        vector<vector<int>> p = {};
        auto ans = sol.findOrder(n, p);
        cout << "Test 4 size: " << ans.size() << " (expected 1)\n";
    }

    {
        int n = 3;
        vector<vector<int>> p = {{1, 0}, {2, 1}};
        auto ans = sol.findOrder(n, p);
        cout << "Test 5 size: " << ans.size() << " (expected 3)\n";
    }

    return 0;
}

/*
 * WALKTHROUGH
 * n=4, edges: 0->1, 0->2, 1->3, 2->3
 * indeg: [0,1,1,2]
 * q=[0]
 * pop 0 => order [0], indeg(1)=0, indeg(2)=0 -> q=[1,2]
 * pop 1 => order [0,1], indeg(3)=1
 * pop 2 => order [0,1,2], indeg(3)=0 -> q=[3]
 * pop 3 => order [0,1,2,3]
 *
 * FAILURE ANALYSIS
 * 1. Reversing edge direction accidentally
 * 2. Forgetting to enqueue newly zero-indegree nodes
 * 3. Not checking final size for cycle detection
 */
