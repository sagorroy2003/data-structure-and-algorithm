/*
 * PROBLEM   : Trapping Rain Water
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/trapping-rain-water/
 * DIFFICULTY: Hard
 * PATTERN   : Two Pointers with Running Bounds
 * TARGET    : 40 minutes
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: PREFIX/SUFFIX MAX ARRAYS
 * leftMax[i]  = max height from left up to i
 * rightMax[i] = max height from right up to i
 * water at i  = min(leftMax[i], rightMax[i]) - height[i]
 * Time : O(n)
 * Space: O(n)
 */

/*
 * APPROACH 2: TWO POINTERS (Optimal Space)
 * Maintain left/right pointers and running leftMax/rightMax.
 * If leftMax <= rightMax, trapped water on left is decided.
 * Else trapped water on right is decided.
 * Time : O(n)
 * Space: O(1)
 */
class Solution {
public:
    int trap(vector<int>& height) {
        int n = (int)height.size();
        if (n == 0) return 0;

        int left = 0;
        int right = n - 1;
        int leftMax = 0;
        int rightMax = 0;
        long long water = 0;

        while (left < right) {
            if (height[left] <= height[right]) {
                if (height[left] >= leftMax) {
                    leftMax = height[left];
                } else {
                    water += leftMax - height[left];
                }
                left++;
            } else {
                if (height[right] >= rightMax) {
                    rightMax = height[right];
                } else {
                    water += rightMax - height[right];
                }
                right--;
            }
        }

        return (int)water;
    }
};

int main() {
    Solution sol;

    vector<int> a1 = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    cout << "Test 1: " << sol.trap(a1) << " (expected 6)\n";

    vector<int> a2 = {4, 2, 0, 3, 2, 5};
    cout << "Test 2: " << sol.trap(a2) << " (expected 9)\n";

    vector<int> a3 = {1, 2, 3, 4};
    cout << "Test 3: " << sol.trap(a3) << " (expected 0)\n";

    vector<int> a4 = {4, 3, 2, 1};
    cout << "Test 4: " << sol.trap(a4) << " (expected 0)\n";

    vector<int> a5 = {2, 0, 2};
    cout << "Test 5: " << sol.trap(a5) << " (expected 2)\n";

    return 0;
}

/*
 * WALKTHROUGH
 * height=[4,2,0,3,2,5]
 * left=0,right=5,leftMax=0,rightMax=0
 * process left side until crossing, accumulating: 0 + 2 + 4 + 1 + 2 = 9
 * answer=9
 *
 * FAILURE ANALYSIS
 * 1. Forgetting to update leftMax/rightMax before adding water
 * 2. Using absolute difference (incorrect)
 * 3. Mishandling equal heights branch causing missed units
 */
