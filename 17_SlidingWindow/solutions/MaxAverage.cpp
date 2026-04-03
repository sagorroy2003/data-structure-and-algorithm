/*
 * PROBLEM   : Maximum Average Subarray I
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/maximum-average-subarray-i/
 * DIFFICULTY: Easy
 * PATTERN   : Fixed-Size Sliding Window
 * TARGET    : 12 minutes
 *
 * You are given an integer array nums consisting of n elements, and an integer k.
 * Find a contiguous subarray whose length is equal to k that has the maximum average value
 * and return this maximum average value.
 *
 * Example: nums = [1, 12, -5, -6, 50, 3], k = 4
 * Subarray [12, -5, -6, 50] has length 4 and average 51/4 = 12.75
 * This is the maximum average.
 * Return 12.75
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: NAIVE (Recalculate Each Window)
 * ────────────────────────────────────────────
 * For each starting position i, calculate sum of k elements.
 * Time: O(n × k) — for each position, sum k elements
 * Space: O(1)
 *
 * Too slow for large k.
 */

/*
 * APPROACH 2: FIXED-SIZE SLIDING WINDOW (Optimal)
 * ──────────────────────────────────────────────────
 * Key insight: Calculate first window sum. As we slide:
 * - Add new element on right
 * - Remove old element on left
 * - Update sum incrementally (no re-summing!)
 *
 * Algorithm:
 * 1. Calculate sum of first k elements
 * 2. Slide window: for each new position, add nums[i], remove nums[i-k]
 * 3. Track maximum sum
 * 4. Return max_sum / k
 *
 * Time: O(n) — single pass, constant operations per iteration
 * Space: O(1) — only sum and max variables
 *
 * Why efficient: Each element added/removed exactly once!
 */

class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        int n = nums.size();

        // Calculate sum of first k elements
        long long window_sum = 0;
        for (int i = 0; i < k; i++) {
            window_sum += nums[i];
        }

        long long max_sum = window_sum;

        // Slide window: remove left, add right
        for (int i = k; i < n; i++) {
            window_sum = window_sum - nums[i - k] + nums[i];
            max_sum = max(max_sum, window_sum);
        }

        return (double)max_sum / k;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<int> nums1 = {1, 12, -5, -6, 50, 3};
    int k1 = 4;
    cout << fixed << setprecision(2);
    cout << "Test 1: nums=[1,12,-5,-6,50,3], k=4: " << sol.findMaxAverage(nums1, k1) << " (expected 12.75)\n";

    // Test 2: All positive
    vector<int> nums2 = {5, 4, 3, 2};
    int k2 = 2;
    cout << "Test 2: nums=[5,4,3,2], k=2: " << sol.findMaxAverage(nums2, k2) << " (expected 4.50)\n";

    // Test 3: All negative
    vector<int> nums3 = {-1, -2, -3, -4};
    int k3 = 2;
    cout << "Test 3: nums=[-1,-2,-3,-4], k=2: " << sol.findMaxAverage(nums3, k3) << " (expected -1.50)\n";

    // Test 4: Single element
    vector<int> nums4 = {5};
    int k4 = 1;
    cout << "Test 4: nums=[5], k=1: " << sol.findMaxAverage(nums4, k4) << " (expected 5.00)\n";

    // Test 5: k equals n
    vector<int> nums5 = {10, 20, 30};
    int k5 = 3;
    cout << "Test 5: nums=[10,20,30], k=3: " << sol.findMaxAverage(nums5, k5) << " (expected 20.00)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: nums = [1, 12, -5, -6, 50, 3], k = 4
 * Indices:      0   1   2   3   4  5
 *
 * Step 1: Calculate first window [0, 3]
 * window_sum = 1 + 12 + (-5) + (-6) = 2
 * max_sum = 2
 *
 * Step 2: Slide to window [1, 4]
 * window_sum = 2 - nums[0] + nums[4] = 2 - 1 + 50 = 51
 * max_sum = max(2, 51) = 51
 *
 * Step 3: Slide to window [2, 5]
 * window_sum = 51 - nums[1] + nums[5] = 51 - 12 + 3 = 42
 * max_sum = max(51, 42) = 51
 *
 * Result: max_sum / k = 51 / 4 = 12.75 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Integer overflow: Sum can exceed int range; use long long
 * 2. Wrong loop bounds: Should start at k, not k-1 or k+1
 * 3. Calculating sum every loop: Negates sliding window benefit; O(n × k)
 * 4. Not tracking max: Only returning last window's average
 * 5. Index off-by-one: Consider window [i-k, i] carefully
 * 6. Comparing doubles: Should return after division, not before
 * 7. Forgetting to initialize max_sum: Should be first window sum, not 0
 *
 * Key insight: Sliding window avoids recalculation!
 * Remove outgoing element, add incoming element, update max.
 * O(n) instead of O(n × k).
 */
