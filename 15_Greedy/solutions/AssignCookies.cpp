/*
 * PROBLEM   : Assign Cookies
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/assign-cookies/
 * DIFFICULTY: Easy
 * PATTERN   : Greedy Matching / Two Pointers
 * TARGET    : 11 minutes
 *
 * Given an array of children's greed factors and cookies' sizes,
 * a child with greed factor g will be satisfied by a cookie of size s if s >= g.
 * Return the maximum number of satisfied children (each child gets at most 1 cookie,
 * each cookie goes to at most 1 child).
 *
 * Example: g = [1,2,3], s = [1,1]
 * Child 1 (greed 1) can have cookie 1 (size 1)
 * Child 2 (greed 2) needs size >= 2 (no such cookie)
 * Answer: 1 satisfied child
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE (Greedy but Suboptimal)
 * ──────────────────────────────────────────────
 * For each child, find smallest cookie that satisfies (greedy).
 * Time: O(n * m) — for each child, search cookies
 * Space: O(1)
 *
 * Issue: Assigns smallest satisfaction first (wastes larger cookies).
 * Example: g=[1,10], s=[1,1,7,10]
 * Child 1 takes cookie 1 (wasting size 1 for very greedy child)
 * Child 2 needs 10, but only 10 is large enough
 * Only 1 satisfied (should be 2!)
 *
 * Better: Sort both and match greedily!
 */

/*
 * APPROACH 2: GREEDY WITH TWO POINTERS (Optimal)
 * ───────────────────────────────────────────────
 * Key insight: Sort both children and cookies.
 * Use two pointers: assign smallest cookie that satisfies least greedy child.
 * If smallest child satisfied, move both pointers.
 * If cookie too small, move to next cookie.
 *
 * Why this works (Exchange Argument):
 * If child i satisfied by cookie j, and child i' < child i (less greedy):
 * If child i' can't be satisfied by any cookie <= j, then child i also can't.
 * So satisfying child i' first never worsens result.
 *
 * Time: O(n log n + m log m) — sorting
 * Space: O(1) if we don't count sort space
 */

class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());  // Sort children's greed
        sort(s.begin(), s.end());  // Sort cookie sizes

        int j = 0;  // Cookie pointer
        int satisfied = 0;

        // Try to satisfy each child with cookies in order
        for (int i = 0; i < g.size() && j < s.size(); i++) {
            // Find smallest cookie that satisfies child i
            while (j < s.size() && s[j] < g[i]) {
                j++;
            }

            // If found a valid cookie, assign and move to next child
            if (j < s.size()) {
                satisfied++;
                j++;
            }
        }

        return satisfied;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<int> g1 = {1, 2, 3};
    vector<int> s1 = {1, 1};
    cout << "Test 1: g=[1,2,3], s=[1,1]: " << sol.findContentChildren(g1, s1) << " (expected 1)\n";

    // Test 2: All satisfied
    vector<int> g2 = {1, 2};
    vector<int> s2 = {1, 2, 3};
    cout << "Test 2: g=[1,2], s=[1,2,3]: " << sol.findContentChildren(g2, s2) << " (expected 2)\n";

    // Test 3: None satisfied
    vector<int> g3 = {10};
    vector<int> s3 = {1, 2};
    cout << "Test 3: g=[10], s=[1,2]: " << sol.findContentChildren(g3, s3) << " (expected 0)\n";

    // Test 4: Exchange argument relevant
    vector<int> g4 = {1, 10};
    vector<int> s4 = {1, 1, 7, 10};
    cout << "Test 4: g=[1,10], s=[1,1,7,10]: " << sol.findContentChildren(g4, s4) << " (expected 2)\n";

    // Test 5: Empty arrays
    vector<int> g5 = {};
    vector<int> s5 = {1, 2};
    cout << "Test 5: g=[], s=[1,2]: " << sol.findContentChildren(g5, s5) << " (expected 0)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: g = [1, 10], s = [1, 1, 7, 10]
 *
 * After sorting:
 * g = [1, 10]
 * s = [1, 1, 7, 10]
 *
 * Greedy Matching:
 * Child 0 (greed=1):
 *   Cookie 0 (size=1): 1 >= 1? YES → assign, satisfied=1, move both
 *   i=1, j=1
 *
 * Child 1 (greed=10):
 *   Cookie 1 (size=1): 1 >= 10? NO → move to next cookie, j=2
 *   Cookie 2 (size=7): 7 >= 10? NO → move to next cookie, j=3
 *   Cookie 3 (size=10): 10 >= 10? YES → assign, satisfied=2, move both
 *   i=2 (exit), j=4 (exit)
 *
 * Result: 2 satisfied ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Not sorting: Trying to match without sorting loses optimality
 * 2. Greedy by largest child first: Wastes large cookies on very greedy children
 * 3. Off-by-one in loop: Using <= instead of < causes out-of-bounds
 * 4. Not moving j correctly: Should increment j every loop, update logic
 * 5. Wrong assignment: Assigning largest cookie to smallest child (inverted greedy)
 *
 * Key insight: Sorting enables greedy matching!
 * Start with least greedy children, use smallest adequate cookies.
 * Exchange argument proves optimality.
 */
