/*
 * PROBLEM   : Trapping Rain Water
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/trapping-rain-water/
 * DIFFICULTY: Hard
 * PATTERN   : Two Pointers
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given the heights of vertical bars, compute how much water can be trapped
 * after raining. Water can only stay above bars when bounded by taller bars.
 *
 * CONSTRAINTS:
 * - 1 <= height.size() <= 2 * 10^4
 * - 0 <= height[i] <= 10^5
 *
 * EDGE CASES:
 * - Monotonically increasing heights
 * - Monotonically decreasing heights
 * - All heights equal
 * - Very small arrays with less than 3 bars
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : For each bar, find tallest bar on its left and right, then compute
//           the trapped water at that position.
// Time    : O(n^2)
// Space   : O(1)
// Why bad : Recomputes left/right maxima for every index.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    int trap(vector<int>& height) {
        int n = (int)height.size();
        int totalWater = 0;

        for (int index = 0; index < n; ++index) {
            int leftMax = 0;
            int rightMax = 0;

            for (int left = 0; left <= index; ++left) {
                leftMax = max(leftMax, height[left]);
            }
            for (int right = index; right < n; ++right) {
                rightMax = max(rightMax, height[right]);
            }

            totalWater += min(leftMax, rightMax) - height[index];
        }

        return totalWater;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Two Pointers
// Idea    : Move the pointer with the smaller boundary inward, because that
//           side's max level is fixed by the smaller side.
// Time    : O(n)
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
public:
    int trap(vector<int>& height) {
        int left = 0;
        int right = (int)height.size() - 1;
        int leftMax = 0;
        int rightMax = 0;
        int trappedWater = 0;

        while (left < right) {
            if (height[left] <= height[right]) {
                leftMax = max(leftMax, height[left]);
                trappedWater += leftMax - height[left];
                ++left;
            } else {
                rightMax = max(rightMax, height[right]);
                trappedWater += rightMax - height[right];
                --right;
            }
        }

        return trappedWater;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    vector<int> height1 = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    assert(sol.trap(height1) == 6);

    // Test 2: Increasing heights
    vector<int> height2 = {1, 2, 3, 4, 5};
    assert(sol.trap(height2) == 0);

    // Test 3: Small array
    vector<int> height3 = {2, 1};
    assert(sol.trap(height3) == 0);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : [0,1,0,2,1,0,1,3,2,1,2,1]
 * Step 1: left=0, right=11, move left because height[left] <= height[right]
 * Step 2: Update leftMax as needed and accumulate water where bars are lower
 * Step 3: Continue shrinking from the smaller boundary side
 * Step 4: Total trapped water becomes 6
 * Output: 6
 *
 * WHAT TO SAY IN INTERVIEW:
 * "Water at any position is determined by the smaller of the best wall on the
 *  left and the best wall on the right. By always moving the smaller boundary,
 *  I can compute the answer in one pass with constant space."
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
