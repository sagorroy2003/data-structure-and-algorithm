/*
 * PROBLEM   : Subsets
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/subsets/
 * DIFFICULTY: Easy
 * PATTERN   : Recursion / Backtracking
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given an integer array, return all possible subsets (the power set). The
 * array contains distinct integers, and the result should not contain duplicates.
 *
 * CONSTRAINTS:
 * - 1 <= nums.size() <= 10
 * - -10 <= nums[i] <= 10
 *
 * EDGE CASES:
 * - Empty array should return [[]]
 * - Single element array
 * - All negative or all positive
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Use bit masking to enumerate all 2^n subsets.
// Time    : O(2^n * n)
// Space   : O(n)
// Why bad : Harder to understand and less flexible for variants.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> result;
        int totalSubsets = 1 << (int)nums.size();
        for (int mask = 0; mask < totalSubsets; ++mask) {
            vector<int> subset;
            for (int index = 0; index < (int)nums.size(); ++index) {
                if (mask & (1 << index)) {
                    subset.push_back(nums[index]);
                }
            }
            result.push_back(subset);
        }
        return result;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Backtracking
// Idea    : For each element, generate all subsets including and excluding it.
// Time    : O(2^n * n)
// Space   : O(n)
// ─────────────────────────────────────────────
class Solution {
private:
    void backtrack(int startIndex, const vector<int>& nums, vector<int>& currentSubset, vector<vector<int>>& result) {
        result.push_back(currentSubset);
        for (int index = startIndex; index < (int)nums.size(); ++index) {
            currentSubset.push_back(nums[index]);
            backtrack(index + 1, nums, currentSubset, result);
            currentSubset.pop_back();
        }
    }

public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> currentSubset;
        backtrack(0, nums, currentSubset, result);
        return result;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    vector<int> nums1 = {1, 2, 3};
    vector<vector<int>> result1 = sol.subsets(nums1);
    assert(result1.size() == 8);

    // Test 2: Single element
    vector<int> nums2 = {1};
    vector<vector<int>> result2 = sol.subsets(nums2);
    assert(result2.size() == 2);

    // Test 3: Empty subset is always included
    vector<int> nums3 = {0};
    vector<vector<int>> result3 = sol.subsets(nums3);
    assert(result3[0].empty());

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : [1, 2, 3]
 * Step 1: Start with [], add to result
 * Step 2: Add 1 -> [1], add to result, recurse from 2
 * Step 3: Add 2 -> [1,2], add to result, recurse from 3
 * Step 4: Add 3 -> [1,2,3], add to result, backtrack
 * Step 5: Continue for all remaining combinations
 * Output: [[], [1], [1,2], [1,2,3], [1,3], [2], [2,3], [3]]
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I generate subsets incrementally. For each element, I decide to include it
 *  or not, which gives 2^n total subsets. Backtracking naturally handles the
 *  exploration and undo logic."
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
