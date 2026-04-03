/*
 * PROBLEM   : Binary Search
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/binary-search/
 * DIFFICULTY: Easy
 * PATTERN   : Standard Binary Search
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given a sorted array of integers and a target value, return the index of
 * the target if it exists, otherwise return -1.
 *
 * CONSTRAINTS:
 * - 1 <= nums.size() <= 10^4
 * - -10^9 <= nums[i] <= 10^9
 * - Array is sorted in ascending order
 *
 * EDGE CASES:
 * - Target not in array
 * - Single element array
 * - Target at boundaries
 * - Duplicates in array (still unique indices)
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Linear scan to find the target.
// Time    : O(n)
// Space   : O(1)
// Why bad : Much slower than binary search on sorted data.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    int search(vector<int>& nums, int target) {
        for (int index = 0; index < (int)nums.size(); ++index) {
            if (nums[index] == target) {
                return index;
            }
        }
        return -1;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Binary Search
// Idea    : Divide search space in half at each step using mid-point comparison.
// Time    : O(log n)
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0;
        int right = (int)nums.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) {
                return mid;
            } else if (nums[mid] < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return -1;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Target exists
    vector<int> nums1 = {-1, 0, 3, 5, 9, 12};
    assert(sol.search(nums1, 9) == 4);

    // Test 2: Target does not exist
    vector<int> nums2 = {-1, 0, 3, 5, 9, 12};
    assert(sol.search(nums2, 13) == -1);

    // Test 3: Single element
    vector<int> nums3 = {5};
    assert(sol.search(nums3, 5) == 0);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : nums = [-1, 0, 3, 5, 9, 12], target = 9
 * Step 1: left=0, right=5, mid=2, nums[2]=3 < 9
 * Step 2: left=3, right=5, mid=4, nums[4]=9
 * Step 3: Found! Return 4
 * Output: 4
 *
 * WHAT TO SAY IN INTERVIEW:
 * "Binary search halves the search space with each comparison. By comparing
 *  the middle element to the target, I can eliminate half the array and
 *  repeat, achieving O(log n) time complexity."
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
