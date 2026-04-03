/*
 * PROBLEM   : Two Sum II - Input Array Is Sorted
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
 * DIFFICULTY: Easy
 * PATTERN   : Opposite Two Pointers
 * TARGET    : 12 minutes
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE
 * Try every pair.
 * Time : O(n^2)
 * Space: O(1)
 */

/*
 * APPROACH 2: TWO POINTERS (Optimal)
 * Since array is sorted:
 * - If sum is too small, move left++ to increase sum
 * - If sum is too large, move right-- to decrease sum
 * Time : O(n)
 * Space: O(1)
 */
class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0;
        int right = (int)numbers.size() - 1;

        while (left < right) {
            long long sum = (long long)numbers[left] + numbers[right];
            if (sum == target) {
                return {left + 1, right + 1};  // 1-indexed
            }
            if (sum < target) {
                left++;
            } else {
                right--;
            }
        }

        return {-1, -1};  // Problem guarantees one solution
    }
};

int main() {
    Solution sol;

    vector<int> a1 = {2, 7, 11, 15};
    auto r1 = sol.twoSum(a1, 9);
    cout << "Test 1: [2,7,11,15], target=9 -> " << r1[0] << "," << r1[1] << " (expected 1,2)\n";

    vector<int> a2 = {2, 3, 4};
    auto r2 = sol.twoSum(a2, 6);
    cout << "Test 2: [2,3,4], target=6 -> " << r2[0] << "," << r2[1] << " (expected 1,3)\n";

    vector<int> a3 = {-1, 0};
    auto r3 = sol.twoSum(a3, -1);
    cout << "Test 3: [-1,0], target=-1 -> " << r3[0] << "," << r3[1] << " (expected 1,2)\n";

    vector<int> a4 = {1, 2, 3, 4, 4, 9, 56, 90};
    auto r4 = sol.twoSum(a4, 8);
    cout << "Test 4: target=8 -> " << r4[0] << "," << r4[1] << " (expected 4,5)\n";

    vector<int> a5 = {-10, -3, 1, 4, 8};
    auto r5 = sol.twoSum(a5, 5);
    cout << "Test 5: target=5 -> " << r5[0] << "," << r5[1] << " (expected 2,4)\n";

    return 0;
}

/*
 * WALKTHROUGH
 * numbers=[2,7,11,15], target=9
 * left=0 (2), right=3 (15), sum=17 > 9 => right--
 * left=0 (2), right=2 (11), sum=13 > 9 => right--
 * left=0 (2), right=1 (7), sum=9 => answer (1,2)
 *
 * FAILURE ANALYSIS
 * 1. Forgetting array is 1-indexed in output
 * 2. Moving wrong pointer when sum mismatch
 * 3. Using left <= right can reuse same element
 */
