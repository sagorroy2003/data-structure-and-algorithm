/*
 * PROBLEM   : Container With Most Water
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/container-with-most-water/
 * DIFFICULTY: Medium
 * PATTERN   : Opposite Two Pointers
 * TARGET    : 22 minutes
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE
 * Check every pair (i, j), compute area.
 * Time : O(n^2)
 * Space: O(1)
 */

/*
 * APPROACH 2: TWO POINTERS (Optimal)
 * Area = min(height[left], height[right]) * (right - left)
 * Move the pointer with smaller height, because width always shrinks,
 * and only increasing limiting height can improve area.
 * Time : O(n)
 * Space: O(1)
 */
class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0;
        int right = (int)height.size() - 1;
        long long best = 0;

        while (left < right) {
            long long h = min(height[left], height[right]);
            long long w = right - left;
            best = max(best, h * w);

            if (height[left] < height[right]) {
                left++;
            } else {
                right--;
            }
        }

        return (int)best;
    }
};

int main() {
    Solution sol;

    vector<int> h1 = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    cout << "Test 1: " << sol.maxArea(h1) << " (expected 49)\n";

    vector<int> h2 = {1, 1};
    cout << "Test 2: " << sol.maxArea(h2) << " (expected 1)\n";

    vector<int> h3 = {4, 3, 2, 1, 4};
    cout << "Test 3: " << sol.maxArea(h3) << " (expected 16)\n";

    vector<int> h4 = {1, 2, 1};
    cout << "Test 4: " << sol.maxArea(h4) << " (expected 2)\n";

    vector<int> h5 = {2, 3, 10, 5, 7, 8, 9};
    cout << "Test 5: " << sol.maxArea(h5) << " (expected 36)\n";

    return 0;
}

/*
 * WALKTHROUGH
 * h=[1,8,6,2,5,4,8,3,7]
 * left=0, right=8 -> area=min(1,7)*8=8, move left
 * left=1, right=8 -> area=min(8,7)*7=49 (best), move right
 * ... continue, best remains 49
 *
 * FAILURE ANALYSIS
 * 1. Moving taller side pointer first (can miss optimum)
 * 2. Computing area with max height instead of min height
 * 3. Off-by-one width calculation
 */
