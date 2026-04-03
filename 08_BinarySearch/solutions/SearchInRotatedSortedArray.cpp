/*
 * PROBLEM   : Search in Rotated Sorted Array
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/search-in-rotated-sorted-array/
 * DIFFICULTY: Medium
 * PATTERN   : Modified Binary Search
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * A sorted array has been rotated at some unknown pivot. Find the target value
 * in this rotated sorted array. All elements are unique.
 *
 * CONSTRAINTS:
 * - 1 <= nums.size() <= 5000
 * - -5000 <= nums[i] <= 5000
 * - -5000 <= target <= 5000
 *
 * EDGE CASES:
 * - Array not rotated (pivot at position 0)
 * - Single element array
 * - Target not in array
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Linear scan to find the target.
// Time    : O(n)
// Space   : O(1)
// Why bad : Does not use the sorted structure efficiently.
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
// APPROACH 2: OPTIMIZED Modified Binary Search
// Idea    : Determine which half is properly sorted, then search accordingly.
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
            }

            if (nums[left] <= nums[mid]) {
                // Left half is properly sorted
                if (target >= nums[left] && target < nums[mid]) {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            } else {
                // Right half is properly sorted
                if (target > nums[mid] && target <= nums[right]) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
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

    // Test 1: Target in rotated part
    vector<int> nums1 = {4, 5, 6, 7, 0, 1, 2};
    assert(sol.search(nums1, 0) == 4);

    // Test 2: Target not found
    vector<int> nums2 = {4, 5, 6, 7, 0, 1, 2};
    assert(sol.search(nums2, 3) == -1);

    // Test 3: Single element
    vector<int> nums3 = {1};
    assert(sol.search(nums3, 1) == 0);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : nums = [4, 5, 6, 7, 0, 1, 2], target = 0
 * Step 1: left=0, right=6, mid=3, nums[3]=7
 * Step 2: Left half [4,5,6,7] is sorted; 0 not in range [4,7]
 * Step 3: Search right half: left=4, right=6, mid=5, nums[5]=1
 * Step 4: Right half [0,1,2] is sorted; 0 is in range [0,2]
 * Step 5: Search left: left=4, mid=4, nums[4]=0
 * Output: 4
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I use binary search but with a twist: I determine which half is properly
 *  sorted at each step, then check if the target lies in that sorted range."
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
