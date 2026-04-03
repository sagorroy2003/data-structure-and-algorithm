/*
 * PROBLEM   : Contains Duplicate
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/contains-duplicate/
 * DIFFICULTY: Easy
 * PATTERN   : Hash Set
 * TARGET    : 10 minutes
 */

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;
        for (int x : nums) {
            if (seen.count(x)) return true;
            seen.insert(x);
        }
        return false;
    }
};

int main() {
    Solution sol;

    vector<int> a1 = {1, 2, 3, 1};
    cout << "Test 1: " << sol.containsDuplicate(a1) << " (expected 1)\n";

    vector<int> a2 = {1, 2, 3, 4};
    cout << "Test 2: " << sol.containsDuplicate(a2) << " (expected 0)\n";

    vector<int> a3 = {1, 1, 1, 3, 3, 4, 3, 2, 4, 2};
    cout << "Test 3: " << sol.containsDuplicate(a3) << " (expected 1)\n";

    vector<int> a4 = {};
    cout << "Test 4: " << sol.containsDuplicate(a4) << " (expected 0)\n";

    return 0;
}

/*
 * FAILURE ANALYSIS
 * 1. Sorting first then checking neighbors: works but O(n log n)
 * 2. Forgetting empty vector case
 * 3. Using map count updates when set membership is enough
 */
