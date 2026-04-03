/*
 * PROBLEM   : Valid Palindrome
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/valid-palindrome/
 * DIFFICULTY: Easy
 * PATTERN   : Two Pointers + Filtering
 * TARGET    : 12 minutes
 */

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPalindrome(string s) {
        int l = 0, r = (int)s.size() - 1;

        while (l < r) {
            while (l < r && !isalnum((unsigned char)s[l])) l++;
            while (l < r && !isalnum((unsigned char)s[r])) r--;

            if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])) {
                return false;
            }
            l++;
            r--;
        }

        return true;
    }
};

int main() {
    Solution sol;

    cout << "Test 1: " << sol.isPalindrome("A man, a plan, a canal: Panama") << " (expected 1)\n";
    cout << "Test 2: " << sol.isPalindrome("race a car") << " (expected 0)\n";
    cout << "Test 3: " << sol.isPalindrome(" ") << " (expected 1)\n";
    cout << "Test 4: " << sol.isPalindrome("0P") << " (expected 0)\n";

    return 0;
}

/*
 * FAILURE ANALYSIS
 * 1. Forgetting to normalize case
 * 2. Comparing punctuation characters directly
 * 3. Using signed char with ctype functions (undefined behavior risk)
 */
