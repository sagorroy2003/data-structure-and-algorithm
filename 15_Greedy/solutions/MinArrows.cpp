/*
 * PROBLEM   : Minimum Number of Arrows to Burst Balloons
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/
 * DIFFICULTY: Hard
 * PATTERN   : Interval Greedy / Activity Selection
 * TARGET    : 38 minutes
 *
 * You have balloons represented as [xstart, xend] intervals.
 * An arrow shot at position x bursts balloons where xstart <= x <= xend.
 * Find the minimum arrows needed to burst all balloons.
 *
 * Example: points = [[10,16], [2,8], [1,6], [7,12]]
 * Sorted: [[1,6], [2,8], [7,12], [10,16]]
 * Shoot at 6: bursts [1,6] and [2,8]
 * Shoot at 11: bursts [7,12] and [10,16]
 * Answer: 2 arrows
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: GREEDY INTERVAL SCHEDULING (Optimal)
 * ──────────────────────────────────────────────────
 * Key insight: Similar to activity selection.
 * Sort by end position. Greedily shoot at end of non-overlapping balloons.
 *
 * Algorithm:
 * 1. Sort balloons by end position
 * 2. Shoot first balloon at its end
 * 3. For each next balloon:
 *    - If it overlaps with last shot, skip (already burst)
 *    - Else, shoot at its end
 *
 * Proof (Exchange Argument):
 * If we have overlapping balloons [a,b] and [c,d] where b < d,
 * shooting at b (end of first) is at least as good as d (end of second).
 * Because b bursts both if they overlap; d only bursts [c,d].
 * Shooting at earliest end leaves room for more balloons.
 *
 * Time: O(n log n) — sorting
 * Space: O(1) — only tracking count and last shot position
 *
 * Edge case: Integer overflow
 * - Coordinates can be up to 2^31 - 1
 * - Comparing end positions is safe (no addition)
 * - But be careful with arithmetic on boundaries
 */

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        if (points.empty()) return 0;

        // Sort by end position
        sort(points.begin(), points.end(), [](const vector<int>& a, const vector<int>& b) {
            // Use long long to avoid overflow in comparison
            return (long long)a[1] < (long long)b[1];
        });

        int arrows = 1;
        long long lastShot = points[0][1];  // Shoot at end of first balloon

        for (int i = 1; i < points.size(); i++) {
            // If current balloon doesn't overlap with last shot
            if ((long long)points[i][0] > lastShot) {
                arrows++;
                lastShot = points[i][1];
            }
        }

        return arrows;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<vector<int>> points1 = {{10, 16}, {2, 8}, {1, 6}, {7, 12}};
    cout << "Test 1: [[10,16],[2,8],[1,6],[7,12]]: " << sol.findMinArrowShots(points1) << " (expected 2)\n";

    // Test 2: All balloons overlap
    vector<vector<int>> points2 = {{1, 2}, {1, 3}, {1, 4}};
    cout << "Test 2: [[1,2],[1,3],[1,4]]: " << sol.findMinArrowShots(points2) << " (expected 1)\n";

    // Test 3: No overlap
    vector<vector<int>> points3 = {{1, 2}, {3, 4}, {5, 6}};
    cout << "Test 3: [[1,2],[3,4],[5,6]]: " << sol.findMinArrowShots(points3) << " (expected 3)\n";

    // Test 4: Single balloon
    vector<vector<int>> points4 = {{0, 10}};
    cout << "Test 4: [[0,10]]: " << sol.findMinArrowShots(points4) << " (expected 1)\n";

    // Test 5: Partial overlaps
    vector<vector<int>> points5 = {{-2147483646, 2147483647}, {2147483646, 2147483647}};
    cout << "Test 5: Large coordinate test: " << sol.findMinArrowShots(points5) << " (expected 2)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: points = [[10,16], [2,8], [1,6], [7,12]]
 *
 * After sorting by end position:
 * [[1,6], [2,8], [7,12], [10,16]]
 * (ends at: 6, 8, 12, 16)
 *
 * Greedy Selection:
 * arrows=1, lastShot=6 (shoot at end of [1,6])
 *
 * Balloon [2,8]:
 *   Does [2,8] overlap with shot at 6?
 *   start (2) <= lastShot (6) <= end (8)? YES
 *   → Already burst, skip
 *
 * Balloon [7,12]:
 *   Does [7,12] overlap with shot at 6?
 *   start (7) > lastShot (6)? YES (no overlap)
 *   → Shoot at end 12
 *   arrows=2, lastShot=12
 *
 * Balloon [10,16]:
 *   Does [10,16] overlap with shot at 12?
 *   start (10) <= lastShot (12) <= end (16)? YES
 *   → Already burst, skip
 *
 * Result: 2 arrows ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong sort comparator: Sorting by start instead of end
 *    → Loses greedy property (shoot as late as possible)
 * 2. Integer overflow: Comparing endpoints without casting to long long
 *    → Can overflow when coordinates are near INT_MAX
 * 3. Wrong overlap check: Using >= instead of >
 *    → Touching balloons (end of one = start of next) treated as overlap
 * 4. Shooting at start instead of end: Not maximizing coverage
 * 5. Not handling empty input: Missing edge case check
 *
 * Key insight: Interval greedy works because:
 * - Sort by end (earliest end first)
 * - Always shoot at end of non-overlapping interval
 * - This leaves maximum room for future balloons (exchange argument)
 */
