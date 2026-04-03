/*
 * PROBLEM   : Maximum Subarray
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/maximum-subarray/
 * DIFFICULTY: Medium
 * PATTERN   : Kadane's Algorithm
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given an integer array, find the contiguous subarray with the largest sum and
 * return that sum. The subarray must contain at least one element.
 *
 * CONSTRAINTS:
 * - 1 <= nums.size() <= 10^5
 * - -10^4 <= nums[i] <= 10^4
 *
 * EDGE CASES:
 * - All elements negative
 * - Single element array
 * - All elements positive
 * - Empty input is not allowed by the problem, but should be handled defensively
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Enumerate every subarray and compute its sum.
// Time    : O(n^2) with prefix sums, O(n^3) if recomputing sums directly
// Space   : O(1)
// Why bad : Too slow for large arrays.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    int maxSubArray(vector<int>& nums) {
        int bestSum = INT_MIN;
        for (int left = 0; left < (int)nums.size(); ++left) {
            int currentSum = 0;
            for (int right = left; right < (int)nums.size(); ++right) {
                currentSum += nums[right];
                bestSum = max(bestSum, currentSum);
            }
        }
        return bestSum;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Kadane's Algorithm
// Idea    : At each index, keep the best subarray sum ending here and decide
//           whether to extend the previous subarray or start fresh.
// Time    : O(n)
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        if (nums.empty()) {
            return 0;
        }

        int bestEndingHere = nums[0];
        int bestSoFar = nums[0];

        for (int index = 1; index < (int)nums.size(); ++index) {
            bestEndingHere = max(nums[index], bestEndingHere + nums[index]);
            bestSoFar = max(bestSoFar, bestEndingHere);
        }

        return bestSoFar;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    vector<int> nums1 = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    assert(sol.maxSubArray(nums1) == 6);

    // Test 2: All negative values
    vector<int> nums2 = {-8, -3, -6, -2, -5, -4};
    assert(sol.maxSubArray(nums2) == -2);

    // Test 3: Single element
    vector<int> nums3 = {5};
    assert(sol.maxSubArray(nums3) == 5);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : [-2, 1, -3, 4, -1, 2, 1, -5, 4]
 * Step 1: bestEndingHere = -2, bestSoFar = -2
 * Step 2: At 1, restart => bestEndingHere = 1, bestSoFar = 1
 * Step 3: At -3, extend => bestEndingHere = -2, bestSoFar = 1
 * Step 4: At 4, restart => bestEndingHere = 4, bestSoFar = 4
 * Step 5: At -1, extend => bestEndingHere = 3, bestSoFar = 4
 * Step 6: At 2, extend => bestEndingHere = 5, bestSoFar = 5
 * Step 7: At 1, extend => bestEndingHere = 6, bestSoFar = 6
 * Output: 6
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I only need the best subarray sum ending at the current index. If the
 *  previous sum is negative, extending it hurts me, so I restart. That gives
 *  an O(n) solution with O(1) extra space."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 20–25 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
