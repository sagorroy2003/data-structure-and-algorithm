/*
 * PROBLEM   : Alien Dictionary
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/alien-dictionary/
 * DIFFICULTY: Hard
 * PATTERN   : Graph + Topological Sort + Invalid Prefix Check
 * TARGET    : 40 minutes
 */

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string alienOrder(vector<string>& words) {
        unordered_map<char, unordered_set<char>> g;
        unordered_map<char, int> indeg;

        for (const string& w : words) {
            for (char c : w) {
                if (!indeg.count(c)) indeg[c] = 0;
            }
        }

        for (int i = 0; i + 1 < (int)words.size(); i++) {
            const string& a = words[i];
            const string& b = words[i + 1];

            int len = min((int)a.size(), (int)b.size());
            int j = 0;
            while (j < len && a[j] == b[j]) j++;

            if (j == len) {
                if (a.size() > b.size()) return "";
                continue;
            }

            char u = a[j], v = b[j];
            if (!g[u].count(v)) {
                g[u].insert(v);
                indeg[v]++;
            }
        }

        queue<char> q;
        for (auto& [c, d] : indeg) {
            if (d == 0) q.push(c);
        }

        string order;
        while (!q.empty()) {
            char u = q.front();
            q.pop();
            order.push_back(u);

            for (char v : g[u]) {
                indeg[v]--;
                if (indeg[v] == 0) q.push(v);
            }
        }

        if ((int)order.size() != (int)indeg.size()) return "";
        return order;
    }
};

int main() {
    Solution sol;

    {
        vector<string> w = {"wrt", "wrf", "er", "ett", "rftt"};
        string ans = sol.alienOrder(w);
        cout << "Test 1: " << ans << " (one valid expected: wertf)\n";
    }

    {
        vector<string> w = {"z", "x"};
        string ans = sol.alienOrder(w);
        cout << "Test 2: " << ans << " (valid: zx)\n";
    }

    {
        vector<string> w = {"z", "x", "z"};
        string ans = sol.alienOrder(w);
        cout << "Test 3 length: " << ans.size() << " (expected 0 due cycle)\n";
    }

    {
        vector<string> w = {"abc", "ab"};
        string ans = sol.alienOrder(w);
        cout << "Test 4 length: " << ans.size() << " (expected 0 invalid prefix)\n";
    }

    {
        vector<string> w = {"a", "b", "ca", "cc"};
        string ans = sol.alienOrder(w);
        cout << "Test 5: " << ans << " (any valid topological order)\n";
    }

    return 0;
}

/*
 * WALKTHROUGH
 * Compare adjacent words and create first-different-char edge.
 * Use Kahn's topological sort on character graph.
 * Invalid case: longer word before its prefix ("abc" before "ab").
 *
 * FAILURE ANALYSIS
 * 1. Not handling invalid prefix edge case
 * 2. Adding duplicate edges (inflates indegree)
 * 3. Returning partial order without cycle check
 */
