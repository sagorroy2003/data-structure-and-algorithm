/*
 * PROBLEM   : Burst Balloons
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/burst-balloons/
 * DIFFICULTY: Hard
 * PATTERN   : Interval DP
 * TARGET    : 38 minutes
 *
 * You have n balloons indexed 0 to n-1.
 * Each balloon has a value nums[i].
 * When you burst balloon i, you get nums[left] * nums[i] * nums[right] coins,
 * where left and right are neighbors of i after previous bursts.
 * Return the maximum coins you can collect.
 *
 * Example: nums = [3, 1, 5, 8]
 * Burst 1: 3 * 1 * 5 = 15 coins, array becomes [3, 5, 8]
 * Burst 5: 3 * 5 * 8 = 120 coins, array becomes [3, 8]
 * Burst 3: 1 * 3 * 8 = 24 coins, array becomes [8]
 * Burst 8: 1 * 8 * 1 = 8 coins
 * Total: 15 + 120 + 24 + 8 = 167 coins
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: OBSERVE THE HARD PART
 * ──────────────────────────────────
 * Bursting balloons seems hard because neighbors change.
 * Naive: Try all permutations of burst order → O(n!)
 *
 * Key insight: Instead of "burst this balloon and update neighbors",
 * think "which balloon to burst LAST in this range?"
 * If balloon k is burst last in range [left+1, right-1]:
 * - All balloons between k and neighbors are already gone
 * - We get nums[left] * nums[k] * nums[right]
 * - Plus: max coins from bursting [left+1, k-1] and [k+1, right-1]
 */

/*
 * APPROACH 2: INTERVAL DP WITH PADDING
 * ──────────────────────────────────────
 * Add padding: insert 1 at start and end to handle boundary.
 * Now nums = [1, ...original..., 1]
 *
 * dp[left][right] = max coins bursting all balloons between left and right
 * (exclusive top and bottom; don't burst left and right boundaries)
 *
 * Recurrence:
 * For each k in (left, right):
 *   If balloon k is last to burst in (left, right):
 *   coins = nums[left] * nums[k] * nums[right] + dp[left][k] + dp[k][right]
 *   dp[left][right] = max of all choices of k
 *
 * Time: O(n³) — O(n²) states, O(n) transition per state
 * Space: O(n²) for DP table
 *
 * Why this works: Padding ensures nums[left] and nums[right] are always defined.
 * Last balloon burst logic handles the changing neighbors elegantly.
 */

class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();

        // Add padding: 1 at start and end
        vector<int> balloons(n + 2);
        balloons[0] = 1;
        balloons[n + 1] = 1;
        for (int i = 0; i < n; i++) {
            balloons[i + 1] = nums[i];
        }

        // dp[left][right] = max coins bursting balloons strictly between left and right
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

        // Iterate over interval length
        for (int len = 1; len <= n; len++) {
            for (int left = 0; left + len + 1 <= n + 2; left++) {
                int right = left + len + 1;

                // Try bursting each balloon k as the last one in (left, right)
                for (int k = left + 1; k < right; k++) {
                    int coins = balloons[left] * balloons[k] * balloons[right]
                              + dp[left][k] + dp[k][right];
                    dp[left][right] = max(dp[left][right], coins);
                }
            }
        }

        // Answer: max coins bursting all balloons (between 0 and n+1)
        return dp[0][n + 1];
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<int> nums1 = {3, 1, 5, 8};
    cout << "Test 1: [3,1,5,8]: " << sol.maxCoins(nums1) << " (expected 167)\n";

    // Test 2: Single balloon
    vector<int> nums2 = {5};
    cout << "Test 2: [5]: " << sol.maxCoins(nums2) << " (expected 5 [1*5*1])\n";

    // Test 3: Two balloons
    vector<int> nums3 = {3, 5};
    cout << "Test 3: [3,5]: " << sol.maxCoins(nums3) << " (expected 15 [1*3*5 or 1*5*3])\n";

    // Test 4: Ascending
    vector<int> nums4 = {1, 2, 3};
    cout << "Test 4: [1,2,3]: " << sol.maxCoins(nums4) << "\n";
    // Burst 2 first: 1*2*3=6, then left with [1,3] → 1*1*3=3, then 1*3*1=3
    // Total: 6+3+3=12

    // Test 5: Single dominant
    vector<int> nums5 = {9};
    cout << "Test 5: [9]: " << sol.maxCoins(nums5) << " (expected 9)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: nums = [3, 1, 5, 8]
 * With padding: balloons = [1, 3, 1, 5, 8, 1] (indices 0-5)
 *
 * Interval DP:
 * dp[i][j] = max coins bursting balloons strictly between index i and j
 *
 * Length 1 (adjacent balloons):
 * dp[0][2] (burst balloon at 1 between padding 0 and 2):
 *   k=1: 1*3*1 = 3 → dp[0][2] = 3
 * dp[1][3] (burst balloon at 2 between 1 and 3):
 *   k=2: 3*1*5 = 15 → dp[1][3] = 15
 * dp[2][4] (burst balloon at 3 between 2 and 4):
 *   k=3: 1*5*8 = 40 → dp[2][4] = 40
 * ...
 *
 * Length 2:
 * dp[0][3] (burst balloons 1,2 between 0 and 3):
 *   k=1: 1*3*5 + dp[0][1] + dp[1][3] = 15 + 0 + 15 = 30
 *   k=2: 1*1*5 + dp[0][2] + dp[2][3] = 5 + 3 + 0 = 8
 *   → dp[0][3] = 30
 * ...
 *
 * Length 4:
 * dp[0][5] (burst all 4 balloons between padding):
 *   Try each balloon as last to burst, combine with subproblems
 *   → Result: 167 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. No padding: Boundary balloons (at start/end) have undefined neighbors
 * 2. Wrong recurrence: Bursting k first (not last) ruins subproblem structure
 * 3. Wrong loop order: Computing smaller intervals before larger (must do bottom-up)
 * 4. Off-by-one: Using <= vs < in loop bounds causes index errors
 * 5. Not initializing: dp table should start at 0 (some subarrays have 0 coins)
 *
 * Key insight: Interval DP shines when optimal solution depends on
 * which element is processed last (not first)! Padding elegantly handles boundaries.
 */
