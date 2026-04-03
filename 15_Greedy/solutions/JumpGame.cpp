/*
 * PROBLEM   : Jump Game II
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/jump-game-ii/
 * DIFFICULTY: Medium
 * PATTERN   : Greedy Jump / Range Greedy
 * TARGET    : 21 minutes
 *
 * Given an array of non-negative integers where each element represents
 * max jump length from that position, find the minimum number of jumps to reach the last index.
 * Assume you can always reach the last index.
 *
 * Example: nums = [2, 3, 1, 1, 4]
 * From index 0: jump 1 step to 1, or 2 steps to 2
 * From index 1 (if reached): can jump up to 3 steps
 * Optimal: jump 1 step to index 1, then jump 3 steps to last index
 * Answer: 2 jumps
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BFS / GREEDY RANGE (Optimal)
 * ─────────────────────────────────────────
 * Key insight: At each step, we're at position i with jump count j.
 * All positions reachable from [start, i] can reach within j+1 jumps.
 * Find farthest reachable j+1, then jump there.
 *
 * Algorithm:
 * 1. Track current range we can reach: [i, curEnd]
 * 2. Within this range, find farthest we can reach: nextEnd
 * 3. When i reaches curEnd, increment jumps and move to nextEnd
 *
 * Time: O(n) — single pass, each element visited once
 * Space: O(1) — only tracking indices
 *
 * Why greedy works:
 * Exchange argument: If we're at curEnd after j jumps,
 * the next jump should reach as far as possible (maximize nextEnd).
 * Reaching nextEnd ensures fewest total jumps.
 */

class Solution {
public:
    int jump(vector<int>& nums) {
        int n = nums.size();
        if (n <= 1) return 0;  // Already at end

        int jumps = 0;
        int curEnd = 0;      // End of range reachable with current jumps
        int nextEnd = 0;     // Farthest we can reach with next jump

        for (int i = 0; i < n - 1; i++) {
            // Update farthest position reachable from i
            nextEnd = max(nextEnd, i + nums[i]);

            // If we've reached end of current range, must jump
            if (i == curEnd) {
                jumps++;
                curEnd = nextEnd;

                // Optimization: if we can reach the end, return
                if (curEnd >= n - 1) break;
            }
        }

        return jumps;
    }
};

/*
 * ALTERNATIVE APPROACH 2: DP (Suboptimal but Clear)
 * ───────────────────────────────────────────────────
 * dp[i] = minimum jumps to reach index i
 * Time: O(n²) — for each position, check all reachable positions
 * Space: O(n)
 *
 * Not shown here; greedy is cleaner.
 */

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<int> nums1 = {2, 3, 1, 1, 4};
    cout << "Test 1: [2,3,1,1,4]: " << sol.jump(nums1) << " (expected 2)\n";

    // Test 2: Two elements
    vector<int> nums2 = {2, 3, 1};
    cout << "Test 2: [2,3,1]: " << sol.jump(nums2) << " (expected 1)\n";

    // Test 3: Single element (already there)
    vector<int> nums3 = {0};
    cout << "Test 3: [0]: " << sol.jump(nums3) << " (expected 0)\n";

    // Test 4: Must jump many times
    vector<int> nums4 = {1, 1, 1, 1};
    cout << "Test 4: [1,1,1,1]: " << sol.jump(nums4) << " (expected 3)\n";

    // Test 5: Large jump early
    vector<int> nums5 = {10, 9, 8, 7, 6};
    cout << "Test 5: [10,9,8,7,6]: " << sol.jump(nums5) << " (expected 1)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: nums = [2, 3, 1, 1, 4]
 * Indices:       0  1  2  3  4  (goal: reach index 4)
 *
 * Initialization: jumps=0, curEnd=0, nextEnd=0
 *
 * i=0: nums[0]=2 (can reach 0+2=2)
 *   nextEnd = max(0, 0+2) = 2
 *   i (0) == curEnd (0)? YES
 *   jumps = 1, curEnd = 2
 *   curEnd (2) >= n-1 (4)? NO, continue
 *
 * i=1: nums[1]=3 (can reach 1+3=4)
 *   nextEnd = max(2, 1+3) = 4
 *   i (1) == curEnd (2)? NO
 *
 * i=2: nums[2]=1 (can reach 2+1=3)
 *   nextEnd = max(4, 2+1) = 4
 *   i (2) == curEnd (2)? YES
 *   jumps = 2, curEnd = 4
 *   curEnd (4) >= n-1 (4)? YES, break
 *
 * Result: 2 jumps ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Not updating nextEnd: Forgetting to track farthest reachable
 * 2. Wrong condition: Using i > curEnd instead of i == curEnd
 * 3. Off-by-one: Using n instead of n-1 for goal
 * 4. Not checking bounds in loop: Should iterate to n-1 to avoid out-of-bounds
 * 5. Returning after first jump: Not continuing to find min jumps
 *
 * Key insight: Greedy range expansion—always jump to maximize reach—
 * proves optimal because there's no reason to jump less far!
 */
