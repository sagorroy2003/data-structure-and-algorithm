/*
 * PROBLEM   : Single Number
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/single-number/
 * DIFFICULTY: Easy
 * PATTERN   : XOR Cancellation
 * TARGET    : 10 minutes
 *
 * Given a non-empty array of integers, every element appears twice except one.
 * Find the single element that appears only once.
 * Must be O(1) space (no hash map or extra array).
 *
 * Example: nums = [2, 2, 1]
 * Element 2 appears twice, element 1 appears once.
 * Return 1.
 *
 * Example: nums = [4, 1, 2, 1, 2]
 * Element 1 and 2 appear twice, element 4 appears once.
 * Return 4.
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: XOR CANCELLATION (Optimal)
 * ───────────────────────────────────────
 * Key insight: a ^ a = 0 (XOR of same elements is 0)
 *              a ^ 0 = a (XOR with 0 is identity)
 *              XOR is commutative and associative
 *
 * If we XOR all elements, pairs cancel out, leaving only the single element!
 *
 * Example: nums = [4, 1, 2, 1, 2]
 * 4 ^ 1 ^ 2 ^ 1 ^ 2
 * = 4 ^ (1 ^ 1) ^ (2 ^ 2)
 * = 4 ^ 0 ^ 0
 * = 4 ✓
 *
 * Why this works:
 * - Commutative: can rearrange terms
 * - Associative: can group pairs
 * - Self-cancellation: same elements XOR to 0
 * - Identity: 0 is identity for XOR
 *
 * Time: O(n) — single pass through array
 * Space: O(1) — only one variable to track result
 *
 * This is the XOR gold standard problem!
 */

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int result = 0;

        for (int num : nums) {
            result ^= num;  // XOR each element; pairs cancel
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
    vector<int> nums1 = {2, 2, 1};
    cout << "Test 1: [2,2,1]: " << sol.singleNumber(nums1) << " (expected 1)\n";

    // Test 2: Example 2 from problem
    vector<int> nums2 = {4, 1, 2, 1, 2};
    cout << "Test 2: [4,1,2,1,2]: " << sol.singleNumber(nums2) << " (expected 4)\n";

    // Test 3: Single element (trivial)
    vector<int> nums3 = {5};
    cout << "Test 3: [5]: " << sol.singleNumber(nums3) << " (expected 5)\n";

    // Test 4: Large single element
    vector<int> nums4 = {0, 0, 1};
    cout << "Test 4: [0,0,1]: " << sol.singleNumber(nums4) << " (expected 1)\n";

    // Test 5: Negative numbers
    vector<int> nums5 = {-2, -2, 1, 1, 4, 1, 4};
    cout << "Test 5: [-2,-2,1,1,4,1,4]: " << sol.singleNumber(nums5) << " (expected -2)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: nums = [4, 1, 2, 1, 2]
 *
 * Initialization: result = 0
 *
 * Iteration 1: num = 4
 *   result = 0 ^ 4 = 4
 *
 * Iteration 2: num = 1
 *   result = 4 ^ 1 = 0b100 ^ 0b001 = 0b101 = 5
 *
 * Iteration 3: num = 2
 *   result = 5 ^ 2 = 0b101 ^ 0b010 = 0b111 = 7
 *
 * Iteration 4: num = 1
 *   result = 7 ^ 1 = 0b111 ^ 0b001 = 0b110 = 6
 *
 * Iteration 5: num = 2
 *   result = 6 ^ 2 = 0b110 ^ 0b010 = 0b100 = 4 ✓
 *
 * Result: 4 ✓
 *
 * Conceptual view (rearranging via commutativity):
 * 4 ^ 1 ^ 2 ^ 1 ^ 2
 * = 4 ^ (1 ^ 1) ^ (2 ^ 2)    [rearrange via commutativity]
 * = 4 ^ 0 ^ 0                [a ^ a = 0]
 * = 4                        [a ^ 0 = a]
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Using sum of all - 2*sum of duplicates:
 *    Works here but fragile (overflow, not generalizable to other patterns)
 * 2. Using hash set:
 *    O(n) space, violates constraint! (question asks O(1) space)
 * 3. Sorting then checking adjacent:
 *    O(n log n) time, O(1) space but slower than XOR
 * 4. Incorrect XOR operator:
 *    Using | (OR) or & (AND) instead; doesn't cancel pairs
 * 5. Forgetting initialization:
 *    Starting result at first element; XOR logic still works but less elegant
 *
 * Key insight: XOR is the Swiss Army knife for "find unpaired" problems!
 * Pairs of any numbers cancel to 0 via XOR.
 */
