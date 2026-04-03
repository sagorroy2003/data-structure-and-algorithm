/*
 * PROBLEM   : Valid Anagram
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/valid-anagram/
 * DIFFICULTY: Easy
 * PATTERN   : Frequency Count
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given two strings, determine whether one is an anagram of the other. The
 * strings contain lowercase English letters in the standard version.
 *
 * CONSTRAINTS:
 * - 1 <= s.length, t.length <= 5 * 10^4
 * - strings contain lowercase English letters
 *
 * EDGE CASES:
 * - Different lengths
 * - Repeated characters
 * - Single-character strings
 * - Empty strings in generalized variants
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Sort both strings and compare them.
// Time    : O(n log n)
// Space   : O(1) or O(n) depending on sorting implementation
// Why bad : Slower than necessary when character range is small.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) {
            return false;
        }
        sort(s.begin(), s.end());
        sort(t.begin(), t.end());
        return s == t;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Frequency Count
// Idea    : Count characters in the first string and subtract counts using the
//           second string. Any non-zero count means the strings differ.
// Time    : O(n)
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) {
            return false;
        }

        array<int, 26> frequency{};
        for (char ch : s) {
            ++frequency[ch - 'a'];
        }
        for (char ch : t) {
            --frequency[ch - 'a'];
        }

        for (int count : frequency) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    assert(sol.isAnagram("anagram", "nagaram") == true);

    // Test 2: Not an anagram
    assert(sol.isAnagram("rat", "car") == false);

    // Test 3: Same letters different counts
    assert(sol.isAnagram("aacc", "ccac") == false);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : s = "anagram", t = "nagaram"
 * Step 1: Count letters in s.
 * Step 2: Subtract counts while scanning t.
 * Step 3: All counts return to zero.
 * Output: true
 *
 * WHAT TO SAY IN INTERVIEW:
 * "An anagram preserves character frequencies. I can store the frequency of
 *  each letter in constant-sized storage and compare counts in linear time."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 10–15 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
