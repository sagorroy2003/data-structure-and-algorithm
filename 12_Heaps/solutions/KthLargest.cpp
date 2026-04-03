/*
 * PROBLEM   : Kth Largest Element in an Array
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/kth-largest-element-in-an-array/
 * DIFFICULTY: Medium
 * PATTERN   : Min-Heap of Size K
 * TARGET    : 20 minutes
 *
 * Given an integer array nums and an integer k,
 * return the kth largest element in the array.
 * Note: It is the kth largest element in sorted order, not the kth distinct element.
 *
 * Example: [3, 2, 1, 5, 6, 4], k = 2
 * Sorted descending: [6, 5, 4, 3, 2, 1]
 * Kth largest (k=2): 5
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: SORT DESCENDING (Simple but Suboptimal)
 * ────────────────────────────────────
 * 1. Sort array in descending order
 * 2. Return nums[k-1]
 * Time: O(n log n) — dominated by sort
 * Space: O(1) if in-place sort used
 *
 * Works but doesn't leverage k being small.
 */

/*
 * APPROACH 2: MIN-HEAP OF SIZE K (Optimal)
 * ──────────────────────────────────────────
 * Key insight: Maintain a min-heap (priority_queue with greater<int>) of size k.
 * The top of this heap is the kth largest element.
 *
 * Algorithm:
 * 1. Build min-heap with first k elements
 * 2. For each remaining element:
 *    - If element > heap.top(), pop min and push element
 * 3. Return heap.top() (smallest of k largest = kth largest)
 *
 * Why min-heap? We want to quickly identify and discard the smallest
 * of our top k candidates when finding a larger element.
 *
 * Time: O(n log k) — iterate n elements, each heap op is O(log k)
 * Space: O(k) — heap size
 *
 * Better than sort when k << n.
 */

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // Min-heap: greater<int> makes priority_queue act as min-heap
        priority_queue<int, vector<int>, greater<int>> minHeap;

        // Add first k elements
        for (int i = 0; i < k; i++) {
            minHeap.push(nums[i]);
        }

        // Maintain heap of size k: if current > min of heap, replace min
        for (int i = k; i < nums.size(); i++) {
            if (nums[i] > minHeap.top()) {
                minHeap.pop();
                minHeap.push(nums[i]);
            }
        }

        // Top of min-heap is kth largest
        return minHeap.top();
    }
};

/*
 * ALTERNATIVE APPROACH 3: QUICKSELECT (Optimal Average)
 * ───────────────────────────────────────────────────────
 * Use quickselect algorithm (like quicksort partition):
 * 1. Partition array around pivot
 * 2. If pivot position == k-1 (from end), return pivot
 * 3. Else recurse on appropriate half
 *
 * Time: O(n) average; O(n²) worst case
 * Space: O(1) in-place
 *
 * Faster in practice for many cases but harder to implement.
 * Not shown here due to complexity.
 */

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<int> nums1 = {3, 2, 1, 5, 6, 4};
    cout << "Test 1: k=2 → " << sol.findKthLargest(nums1, 2) << " (expected 5)\n";

    // Test 2: Duplicate elements
    vector<int> nums2 = {5, 5, 5, 5};
    cout << "Test 2: k=1 → " << sol.findKthLargest(nums2, 1) << " (expected 5)\n";

    // Test 3: k = n (get minimum)
    vector<int> nums3 = {1, 2, 3, 4, 5};
    cout << "Test 3: k=5 → " << sol.findKthLargest(nums3, 5) << " (expected 1)\n";

    // Test 4: k = 1 (get maximum)
    vector<int> nums4 = {1, 2, 3, 4, 5};
    cout << "Test 4: k=1 → " << sol.findKthLargest(nums4, 1) << " (expected 5)\n";

    // Test 5: Negative numbers
    vector<int> nums5 = {-1, -2, -3, 0, 1, 2};
    // Sorted descending: [2, 1, 0, -1, -2, -3]
    // k=3 → 0
    cout << "Test 5: k=3 → " << sol.findKthLargest(nums5, 3) << " (expected 0)\n";

    // Test 6: k = 2 for small array
    vector<int> nums6 = {10, 2};
    cout << "Test 6: k=2 → " << sol.findKthLargest(nums6, 2) << " (expected 2)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: nums = [3, 2, 1, 5, 6, 4], k = 2
 * Sorted descending: [6, 5, 4, 3, 2, 1]
 * 2nd largest should be 5
 *
 * Build min-heap with first k=2 elements:
 *   Push 3: [3]
 *   Push 2: [2, 3] (min-heap, so 2 at top)
 *
 * Process remaining elements:
 *   nums[2] = 1: 1 > 2? NO, skip
 *   nums[3] = 5: 5 > 2? YES → pop 2, push 5
 *     Heap: [3, 5] (min-heap, 3 at top)
 *   nums[4] = 6: 6 > 3? YES → pop 3, push 6
 *     Heap: [5, 6] (min-heap, 5 at top)
 *   nums[5] = 4: 4 > 5? NO, skip
 *
 * Return heap.top() = 5 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Using max-heap instead of min-heap: Would get wrong element (kth largest becomes max)
 * 2. Wrong condition: Using nums[i] < minHeap.top() instead of >
 *    → Would keep k smallest instead of k largest
 * 3. Not building initial heap: Assuming all elements, forgetting first k
 * 4. Off-by-one: Processing from k instead of k gives k+1 elements
 * 5. Returning wrong value: Returning heap of wrong size or wrong index
 *
 * Key insight: Min-heap perfectly filters k largest by always discarding
 * the smallest candidate when a larger element arrives. Optimal for k << n!
 */
