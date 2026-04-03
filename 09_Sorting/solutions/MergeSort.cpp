/*
 * PROBLEM   : Merge Sorted Array
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/merge-sorted-array/
 * DIFFICULTY: Easy
 * PATTERN   : Merge + Two Pointers
 * TARGET    : 12 minutes
 *
 * Given two sorted integer arrays nums1 and nums2, merge nums2 into nums1 as one sorted array.
 * nums1 has length m + n, with first m elements and last n as empty slots.
 * nums2 has length n. Merge in-place (O(1) extra space).
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE
 * ─────────────────────────
 * 1. Copy nums2 into nums1's empty slots
 * 2. Sort entire nums1
 * Time: O((m+n) log(m+n)) — dominated by sort
 * Space: O(1) if we count in-place sort as constant
 *
 * Code (commented out):
 * for (int i = 0; i < n; i++) nums1[m + i] = nums2[i];
 * std::sort(nums1.begin(), nums1.end());
 */

/*
 * APPROACH 2: MERGE FROM BACK (Optimized)
 * ────────────────────────────────────────
 * Since nums1 has m+n length with empty slots at end, we work backwards:
 * 1. Start from end of both arrays
 * 2. Compare nums1[m-1] and nums2[n-1], place larger at nums1[m+n-1]
 * 3. Move corresponding pointer backward
 * 4. Continue until nums2 is exhausted (nums1 elements already in place)
 *
 * Time: O(m + n), single pass backward
 * Space: O(1), only pointers
 * Stability: Not applicable (merging, not sorting)
 */

class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int p1 = m - 1;           // Pointer at end of nums1's actual data
        int p2 = n - 1;           // Pointer at end of nums2
        int pMerge = m + n - 1;   // Pointer at end of nums1 (empty slots available)

        // Merge from back: always pick larger element and move it to pMerge
        while (p1 >= 0 && p2 >= 0) {
            if (nums1[p1] > nums2[p2]) {
                nums1[pMerge] = nums1[p1];
                p1--;
            } else {
                nums1[pMerge] = nums2[p2];
                p2--;
            }
            pMerge--;
        }

        // If nums2 has remaining elements, copy them
        // (nums1 remaining elements are already in place)
        while (p2 >= 0) {
            nums1[pMerge] = nums2[p2];
            p2--;
            pMerge--;
        }
    }
};

/*
 * TEST CASES
 */
int main() {
    // Test 1: Normal case with both arrays having elements
    {
        vector<int> nums1 = {1, 2, 3, 0, 0, 0};
        vector<int> nums2 = {2, 5, 6};
        int m = 3, n = 3;
        Solution sol;
        sol.merge(nums1, m, nums2, n);
        // Expected: {1, 2, 2, 3, 5, 6}
        cout << "Test 1: ";
        for (int x : nums1) cout << x << " ";
        cout << "\n";
    }

    // Test 2: nums2 has all larger elements
    {
        vector<int> nums1 = {1};
        vector<int> nums2 = {0};
        int m = 1, n = 1;
        Solution sol;
        sol.merge(nums1, m, nums2, n);
        // Expected: {0, 1}
        cout << "Test 2: ";
        for (int x : nums1) cout << x << " ";
        cout << "\n";
    }

    // Test 3: nums1 is empty (all from nums2)
    {
        vector<int> nums1 = {0};
        vector<int> nums2 = {1};
        int m = 0, n = 1;
        Solution sol;
        sol.merge(nums1, m, nums2, n);
        // Expected: {1}
        cout << "Test 3: ";
        for (int x : nums1) cout << x << " ";
        cout << "\n";
    }

    // Test 4: Duplicate elements
    {
        vector<int> nums1 = {4, 5, 6, 0, 0, 0};
        vector<int> nums2 = {1, 2, 3};
        int m = 3, n = 3;
        Solution sol;
        sol.merge(nums1, m, nums2, n);
        // Expected: {1, 2, 3, 4, 5, 6}
        cout << "Test 4: ";
        for (int x : nums1) cout << x << " ";
        cout << "\n";
    }

    // Test 5: Negative numbers
    {
        vector<int> nums1 = {-1, 0, 3, 0, 0};
        vector<int> nums2 = {-2, 1};
        int m = 3, n = 2;
        Solution sol;
        sol.merge(nums1, m, nums2, n);
        // Expected: {-2, -1, 0, 1, 3}
        cout << "Test 5: ";
        for (int x : nums1) cout << x << " ";
        cout << "\n";
    }

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3
 *
 * Initial state:
 *   nums1: [1, 2, 3, 0, 0, 0]  (p1 = 2, pMerge = 5)
 *   nums2: [2, 5, 6]           (p2 = 2)
 *
 * Iteration 1: nums1[2]=3 vs nums2[2]=6 → 6 > 3, place 6 at nums1[5]
 *   nums1: [1, 2, 3, 0, 0, 6]  (p1 = 2, pMerge = 4, p2 = 1)
 *
 * Iteration 2: nums1[2]=3 vs nums2[1]=5 → 5 > 3, place 5 at nums1[4]
 *   nums1: [1, 2, 3, 0, 5, 6]  (p1 = 2, pMerge = 3, p2 = 0)
 *
 * Iteration 3: nums1[2]=3 vs nums2[0]=2 → 3 > 2, place 3 at nums1[3]
 *   nums1: [1, 2, 3, 3, 5, 6]  (p1 = 1, pMerge = 2, p2 = 0)
 *
 * Iteration 4: nums1[1]=2 vs nums2[0]=2 → 2 = 2 (not >), place 2 at nums1[2]
 *   nums1: [1, 2, 2, 3, 5, 6]  (p1 = 1, pMerge = 1, p2 = -1)
 *
 * p2 < 0, loop exits, p1 elements already in place.
 * Result: [1, 2, 2, 3, 5, 6] ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * Common mistakes:
 * 1. Merging from front: requires shifting, O(m*n) time
 * 2. Not handling case where p1 or p2 exhausts early
 * 3. Forgetting the second while: if nums2 has remaining elements, they won't be copied
 * 4. Off-by-one errors in pointer initialization or comparisons
 * 5. Assuming nums1[p1] > nums2[p2] always (use >= for stability if needed, but arrays are unordered among themselves)
 *
 * Key insight: Working backward leverages the empty slots in nums1—no need for extra space!
 */
