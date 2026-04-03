/*
 * PROBLEM   : Largest Number
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/largest-number/
 * DIFFICULTY: Medium
 * PATTERN   : Custom Comparator
 * TARGET    : 22 minutes
 *
 * Given an array of non-negative integers, arrange them such that when concatenated,
 * they form the largest possible number. The result may be very large;
 * return it as a string.
 *
 * Example: [3, 30, 34, 5, 9] → "9534330"
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE
 * ──────────────────────
 * 1. Generate all permutations of the array
 * 2. For each permutation, concatenate numbers and compare
 * 3. Return the maximum
 * Time: O(n! * n log n) — factorial permutations, each takes O(n log n) to concatenate
 * Space: O(n) for recursion stack
 *
 * Only viable for n < 10.
 * Code (commented out):
 * vector<int> arr = nums;
 * sort(arr.begin(), arr.end());
 * string maxNum = "";
 * do {
 *     string curr = "";
 *     for (int x : arr) curr += to_string(x);
 *     maxNum = max(maxNum, curr);
 * } while (next_permutation(arr.begin(), arr.end()));
 * return maxNum;
 */

/*
 * APPROACH 2: CUSTOM COMPARATOR SORT (Optimized)
 * ──────────────────────────────────────────────
 * Key insight: Don't sort by value; sort by concatenation result.
 * For two numbers a and b, compare (a+b) vs (b+a) as strings.
 * If a+b > b+a, then a should come before b.
 *
 * Why? Concatenation order is transitive:
 *   If a beats b and b beats c, then a beats c in final concatenation.
 *   This defines a total ordering, so sort works.
 *
 * Time: O(n log n) sorting + O(n * d) comparisons where d = average digits
 * Space: O(1) if we don't count the string temporary in comparator
 *
 * Edge case: All zeros → result should be "0", not "000..."
 */

class Solution {
public:
    string largestNumber(vector<int>& nums) {
        // Convert integers to strings for easier concatenation
        vector<string> strs;
        for (int num : nums) {
            strs.push_back(to_string(num));
        }

        // Sort using custom comparator: compare concatenations
        // a+b > b+a means a should come first (larger result)
        sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
            return a + b > b + a;
        });

        // Build result
        string result = "";
        for (const string& s : strs) {
            result += s;
        }

        // Edge case: if all zeros, "000..." should be "0"
        if (result[0] == '0') {
            return "0";
        }

        return result;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Normal case with mixed digits
    {
        vector<int> nums = {3, 30, 34, 5, 9};
        cout << "Test 1: " << sol.largestNumber(nums) << "\n";
        // Expected: "9534330"
    }

    // Test 2: All zeros
    {
        vector<int> nums = {0, 0, 0};
        cout << "Test 2: " << sol.largestNumber(nums) << "\n";
        // Expected: "0"
    }

    // Test 3: Single element
    {
        vector<int> nums = {42};
        cout << "Test 3: " << sol.largestNumber(nums) << "\n";
        // Expected: "42"
    }

    // Test 4: Numbers with same digit prefix
    {
        vector<int> nums = {10, 2, 1};
        cout << "Test 4: " << sol.largestNumber(nums) << "\n";
        // Expected: "2110" (2 + 1 + 10, not 1 + 10 + 2)
    }

    // Test 5: Large numbers
    {
        vector<int> nums = {121, 12};
        cout << "Test 5: " << sol.largestNumber(nums) << "\n";
        // Expected: "12121" (12 + 121 > 121 + 12)
    }

    // Test 6: With leading zero in result (after one number)
    {
        vector<int> nums = {0, 0, 0, 1};
        cout << "Test 6: " << sol.largestNumber(nums) << "\n";
        // Expected: "1000" (1 first, then zeros)
        // But edge case: if we had just [0, 0], output "0" not "00"
    }

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: [3, 30, 34, 5, 9]
 * Convert to strings: ["3", "30", "34", "5", "9"]
 *
 * Comparator logic:
 * - "3" vs "30": "330" vs "303" → "330" > "303" → "3" comes first
 * - "3" vs "5":  "35" vs "53" → "35" < "53" → "5" comes first
 * - "5" vs "9":  "59" vs "95" → "59" < "95" → "9" comes first
 * - "34" vs "3": "343" vs "334" → "343" > "334" → "34" comes first
 * - "30" vs "34": "3034" vs "3430" → "3034" < "3430" → "34" comes first
 *
 * After sorting: ["9", "5", "34", "3", "30"]
 * Concatenate: "9534330" ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong comparator: sorted by value alone → "9534330" looks right by chance,
 *    but test [3, 30, 34] → sorted by value "330, 34" gives "33034" (wrong!)
 *    Correct: "3" + "34" = "334" vs "34" + "3" = "343" → "34" first → "34330" ✓
 * 2. Missing edge case: [0, 0] should return "0", not "00"
 * 3. Integer overflow: Not an issue since we work with strings
 * 4. Comparing wrong direction: > not < in comparator
 *    Using < gives ascending order (smallest concatenations first), wrong result
 *
 * Key insight: String concatenation defines a valid total ordering.
 * This is a beautiful application of custom comparators!
 */
