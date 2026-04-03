/*
 * PROBLEM   : Sliding Window Maximum
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/sliding-window-maximum/
 * DIFFICULTY: Medium
 * PATTERN   : Fixed-Size Window with Deque
 * TARGET    : 24 minutes
 *
 * You are given an array of integers nums, there is a sliding window of size k
 * which is moving from the very left of the array to the very right.
 * You can only see the k numbers in the window.
 * Each time the sliding window moves right by one position, return an array of
 * the maximum in each window.
 *
 * Example: nums = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
 * Window [1, 3, -1]: max = 3
 * Window [3, -1, -3]: max = 3
 * Window [-1, -3, 5]: max = 5
 * Window [-3, 5, 3]: max = 5
 * Window [5, 3, 6]: max = 6
 * Window [3, 6, 7]: max = 7
 * Return [3, 3, 5, 5, 6, 7]
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: NAIVE (Recalculate Max Each Window)
 * ───────────────────────────────────────────────
 * For each window, find max of k elements.
 * Time: O(n × k) — n windows, k elements per window
 * Space: O(1)
 *
 * Inefficient for large k.
 */

/*
 * APPROACH 2: DEQUE + SLIDING WINDOW (Optimal)
 * ──────────────────────────────────────────────
 * Key insight: Deque stores indices of useful elements (decreasing values).
 * Remove indices outside current window from front.
 * Remove smaller indices from back when adding new element.
 * Front of deque is max of current window.
 *
 * Why deque works:
 * - Decreasing order maintained by removing smaller elements
 * - Front always has current window's max
 * - Old elements automatically removed when pointers pass them
 * - Each element added once and removed once → O(n)
 *
 * Algorithm:
 * 1. Maintain deque of indices in decreasing order of values
 * 2. For each new element at index i:
 *    - Remove indices outside window (< i - k + 1)
 *    - Remove indices with smaller values from back
 *    - Add current index to back
 *    - Window max is nums[deque.front()]
 *
 * Time: O(n) — each index processed once
 * Space: O(k) — deque size at most k
 */

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        vector<int> result;
        deque<int> dq;  // Store indices in decreasing order of values

        for (int i = 0; i < nums.size(); i++) {
            // Remove indices outside current window
            if (!dq.empty() && dq.front() == i - k) {
                dq.pop_front();
            }

            // Remove indices with smaller values (they can't be max anymore)
            while (!dq.empty() && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }

            // Add current index
            dq.push_back(i);

            // Once window is filled (i >= k-1), add max to result
            if (i >= k - 1) {
                result.push_back(nums[dq.front()]);
            }
        }

        return result;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<int> nums1 = {1, 3, -1, -3, 5, 3, 6, 7};
    int k1 = 3;
    vector<int> result1 = sol.maxSlidingWindow(nums1, k1);
    cout << "Test 1: nums=[1,3,-1,-3,5,3,6,7], k=3: ";
    for (int x : result1) cout << x << " ";
    cout << "(expected: 3 3 5 5 6 7)\n";

    // Test 2: All increasing (easy deque test)
    vector<int> nums2 = {1, 2, 3, 4};
    int k2 = 2;
    vector<int> result2 = sol.maxSlidingWindow(nums2, k2);
    cout << "Test 2: nums=[1,2,3,4], k=2: ";
    for (int x : result2) cout << x << " ";
    cout << "(expected: 2 3 4)\n";

    // Test 3: All decreasing
    vector<int> nums3 = {4, 3, 2, 1};
    int k3 = 2;
    vector<int> result3 = sol.maxSlidingWindow(nums3, k3);
    cout << "Test 3: nums=[4,3,2,1], k=2: ";
    for (int x : result3) cout << x << " ";
    cout << "(expected: 4 3 2)\n";

    // Test 4: Single element window
    vector<int> nums4 = {10, 20, 30};
    int k4 = 1;
    vector<int> result4 = sol.maxSlidingWindow(nums4, k4);
    cout << "Test 4: nums=[10,20,30], k=1: ";
    for (int x : result4) cout << x << " ";
    cout << "(expected: 10 20 30)\n";

    // Test 5: Window size equals array size
    vector<int> nums5 = {5, 3, 2, 8};
    int k5 = 4;
    vector<int> result5 = sol.maxSlidingWindow(nums5, k5);
    cout << "Test 5: nums=[5,3,2,8], k=4: ";
    for (int x : result5) cout << x << " ";
    cout << "(expected: 8)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: nums = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
 * Indices:      0  1   2   3  4  5  6  7
 *
 * i=0, nums[0]=1: dq=[0], window not filled
 * i=1, nums[1]=3: dq=[0], nums[0]=1 < nums[1]=3 → pop 0; dq=[1], window not filled
 * i=2, nums[2]=-1: dq=[1,2], window filled (i >= k-1=2), result=[3]
 *
 * i=3, nums[3]=-3: Remove i-k=-1 (not applicable), pop 2 (-1 < -3? NO)
 *                  dq=[1,2,3], window filled, result=[3, 3]
 *
 * i=4, nums[4]=5: Remove i-k=1 → pop 1 from front
 *                 dq=[2,3], pop 3 (-3 < 5? YES) → dq=[2], pop 2 (-1 < 5? YES) → dq=[]
 *                 dq=[4], window filled, result=[3, 3, 5]
 *
 * i=5, nums[5]=3: Remove front? 4 == i-k=2? NO; keep 4
 *                 pop 4 from back? 5 <= 3? NO; keep 4
 *                 dq=[4,5], window filled, result=[3, 3, 5, 5]
 *
 * i=6, nums[6]=6: Remove front? 4 == i-k=3? NO
 *                 pop 5 from back? 3 <= 6? YES → dq=[4]
 *                 pop 4 from back? 5 <= 6? YES → dq=[]
 *                 dq=[6], window filled, result=[3, 3, 5, 5, 6]
 *
 * i=7, nums[7]=7: Remove front? 6 == i-k=4? NO
 *                 pop 6 from back? 6 <= 7? YES → dq=[]
 *                 dq=[7], window filled, result=[3, 3, 5, 5, 6, 7]
 *
 * Result: [3, 3, 5, 5, 6, 7] ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Storing values instead of indices: Need indices to check window bounds
 * 2. Not removing front element: Old indices pile up, max incorrect
 * 3. Removing too early: Popping when i-k >= index, not i-k == index
 * 4. Wrong pop condition: Should be nums[back] <= nums[i], not <
 * 5. Adding max before window full: Should check i >= k-1 before result push
 * 6. Using priority queue: Doesn't efficiently remove from middle
 * 7. Resetting deque per window: Should maintain incrementally
 *
 * Key insight: Deque maintains decreasing order!
 * Front is always max. New elements pop smaller ones from back.
 * Old indices pop from front. O(n) amortized!
 */
