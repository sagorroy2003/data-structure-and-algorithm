/*
 * PROBLEM   : Two Sum
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/two-sum/
 * DIFFICULTY: Easy
 * PATTERN   : HashMap
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given an integer array and a target value, return the indices of two distinct
 * elements whose sum equals the target. Exactly one valid answer is guaranteed.
 *
 * CONSTRAINTS:
 * - 2 <= nums.size() <= 10^5
 * - -10^9 <= nums[i] <= 10^9
 * - -10^9 <= target <= 10^9
 *
 * EDGE CASES:
 * - Minimal array of size 2
 * - Negative numbers
 * - Duplicate values
 * - Target formed by repeated values
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Check every pair of indices and return the first match.
// Time    : O(n^2)
// Space   : O(1)
// Why bad : Too slow for large arrays.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        for (int i = 0; i < (int)nums.size(); ++i) {
            for (int j = i + 1; j < (int)nums.size(); ++j) {
                if (nums[i] + nums[j] == target) {
                    return {i, j};
                }
            }
        }
        return {};
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED HashMap
// Idea    : Store each number's index; for each element, check whether the
//           complement has already been seen.
// Time    : O(n)
// Space   : O(n)
// ─────────────────────────────────────────────
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> indexByValue;

        for (int currentIndex = 0; currentIndex < (int)nums.size(); ++currentIndex) {
            int currentValue = nums[currentIndex];
            int complement = target - currentValue;

            auto it = indexByValue.find(complement);
            if (it != indexByValue.end()) {
                return {it->second, currentIndex};
            }

            indexByValue[currentValue] = currentIndex;
        }

        return {};
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    vector<int> nums1 = {2, 7, 11, 15};
    vector<int> result1 = sol.twoSum(nums1, 9);
    assert((result1 == vector<int>{0, 1}));

    // Test 2: Edge case with duplicates
    vector<int> nums2 = {3, 3};
    vector<int> result2 = sol.twoSum(nums2, 6);
    assert((result2 == vector<int>{0, 1}));

    // Test 3: Negative numbers
    vector<int> nums3 = {-1, -2, -3, -4, -5};
    vector<int> result3 = sol.twoSum(nums3, -8);
    assert((result3 == vector<int>{2, 4}));

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : [2, 7, 11, 15], target = 9
 * Step 1: Store 2 at index 0.
 * Step 2: At index 1, current value is 7 and complement is 2.
 * Step 3: 2 was already seen at index 0, so return [0, 1].
 * Output: [0, 1]
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I can avoid checking all pairs by remembering previously seen values in a
 *  hash map. That lets me find the complement in O(1) average time, reducing
 *  the total complexity from O(n^2) to O(n)."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 10–15 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
