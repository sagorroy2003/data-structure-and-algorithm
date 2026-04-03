/*
 * PROBLEM   : Running Sum of 1d Array
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/running-sum-of-1d-array/
 * DIFFICULTY: Easy
 * PATTERN   : Prefix Accumulation
 * TARGET    : 10 minutes
 */

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> ans(nums.size());
        int pref = 0;
        for (int i = 0; i < (int)nums.size(); i++) {
            pref += nums[i];
            ans[i] = pref;
        }
        return ans;
    }
};

int main() {
    Solution sol;

    vector<int> a1 = {1, 2, 3, 4};
    auto r1 = sol.runningSum(a1);
    cout << "Test 1: ";
    for (int x : r1) cout << x << " ";
    cout << "(expected 1 3 6 10)\n";

    vector<int> a2 = {1, 1, 1, 1, 1};
    auto r2 = sol.runningSum(a2);
    cout << "Test 2: ";
    for (int x : r2) cout << x << " ";
    cout << "(expected 1 2 3 4 5)\n";

    vector<int> a3 = {3, 1, 2, 10, 1};
    auto r3 = sol.runningSum(a3);
    cout << "Test 3: ";
    for (int x : r3) cout << x << " ";
    cout << "(expected 3 4 6 16 17)\n";

    return 0;
}

/*
 * FAILURE ANALYSIS
 * 1. Updating result before adding current value
 * 2. Reusing input array unintentionally when immutable expected
 * 3. Off-by-one loop bounds
 */
