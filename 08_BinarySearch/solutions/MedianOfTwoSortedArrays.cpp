/*
 * PROBLEM   : Median of Two Sorted Arrays
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/median-of-two-sorted-arrays/
 * DIFFICULTY: Hard
 * PATTERN   : Binary Search
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given two sorted arrays of integers, find the median of the combined array.
 * The overall run time complexity should be O(log(min(m, n))).
 *
 * CONSTRAINTS:
 * - 0 <= nums1.size(), nums2.size() <= 1000
 * - -10^6 <= nums1[i], nums2[i] <= 10^6
 *
 * EDGE CASES:
 * - One or both arrays are empty
 * - Arrays have different lengths
 * - Combined length is odd or even
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Merge both arrays, sort, find median.
// Time    : O((m + n) log(m + n))
// Space   : O(m + n)
// Why bad : Requested time is O(log(min(m, n))), this is too slow.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        vector<int> combined;
        for (int num : nums1) combined.push_back(num);
        for (int num : nums2) combined.push_back(num);
        sort(combined.begin(), combined.end());

        int n = combined.size();
        if (n % 2 == 1) {
            return combined[n / 2];
        } else {
            return (combined[n / 2 - 1] + combined[n / 2]) / 2.0;
        }
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Binary Search
// Idea    : Binary search to partition the smaller array such that the left
//           partition contains the smaller half of combined elements.
// Time    : O(log(min(m, n)))
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // Ensure nums1 is the smaller array for simpler binary search
        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        int m = nums1.size();
        int n = nums2.size();
        int low = 0;
        int high = m;

        while (low <= high) {
            int cut1 = (low + high) / 2;
            int cut2 = (m + n + 1) / 2 - cut1;

            int left1 = (cut1 == 0) ? INT_MIN : nums1[cut1 - 1];
            int right1 = (cut1 == m) ? INT_MAX : nums1[cut1];

            int left2 = (cut2 == 0) ? INT_MIN : nums2[cut2 - 1];
            int right2 = (cut2 == n) ? INT_MAX : nums2[cut2];

            if (left1 <= right2 && left2 <= right1) {
                // Found the correct partition
                if ((m + n) % 2 == 0) {
                    return (max(left1, left2) + min(right1, right2)) / 2.0;
                } else {
                    return max(left1, left2);
                }
            } else if (left1 > right2) {
                high = cut1 - 1;
            } else {
                low = cut1 + 1;
            }
        }

        return -1.0;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Different sizes
    vector<int> nums1 = {1, 3};
    vector<int> nums2 = {2};
    assert(abs(sol.findMedianSortedArrays(nums1, nums2) - 2.0) < 1e-6);

    // Test 2: Even combined length
    vector<int> nums3 = {1, 2};
    vector<int> nums4 = {3, 4};
    assert(abs(sol.findMedianSortedArrays(nums3, nums4) - 2.5) < 1e-6);

    // Test 3: One empty array
    vector<int> nums5 = {2};
    vector<int> nums6 = {};
    assert(abs(sol.findMedianSortedArrays(nums5, nums6) - 2.0) < 1e-6);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : nums1 = [1, 3], nums2 = [2]
 * Step 1: Binary search partitions nums1 to find where its elements end.
 * Step 2: cut1=1, cut2=1: left1=1, right1=3, left2=INT_MIN, right2=2
 * Step 3: left1=1 <= right2=2 and left2=INT_MIN <= right1=3
 * Step 4: Median = (max(1, INT_MIN) + min(3, 2)) / 2.0 = 2.0
 * Output: 2.0
 *
 * WHAT TO SAY IN INTERVIEW:
 * "The key insight is to partition both arrays so that the left partition
 *  contains the smaller half. I use binary search to find the partition point
 *  in the smaller array, which determines the partition in the larger array."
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
