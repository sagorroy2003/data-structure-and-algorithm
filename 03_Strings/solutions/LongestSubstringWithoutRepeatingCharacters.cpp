/*
 * PROBLEM   : Longest Substring Without Repeating Characters
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/longest-substring-without-repeating-characters/
 * DIFFICULTY: Medium
 * PATTERN   : Sliding Window
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given a string, return the length of the longest substring without repeated
 * characters. The substring must be contiguous.
 *
 * CONSTRAINTS:
 * - 0 <= s.length <= 5 * 10^4
 * - s may contain ASCII characters in generalized variants
 *
 * EDGE CASES:
 * - Empty string
 * - All characters unique
 * - All characters same
 * - Repeated character after a long gap
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Check every substring and verify whether all characters are unique.
// Time    : O(n^3) or O(n^2) with a set-based check
// Space   : O(min(n, charset))
// Why bad : Too slow for long strings.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    int lengthOfLongestSubstring(string s) {
        int bestLength = 0;
        for (int left = 0; left < (int)s.size(); ++left) {
            unordered_set<char> seen;
            for (int right = left; right < (int)s.size(); ++right) {
                if (seen.count(s[right])) {
                    break;
                }
                seen.insert(s[right]);
                bestLength = max(bestLength, right - left + 1);
            }
        }
        return bestLength;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Sliding Window
// Idea    : Maintain a window with unique characters and move the left pointer
//           when a duplicate appears.
// Time    : O(n)
// Space   : O(min(n, charset))
// ─────────────────────────────────────────────
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_map<char, int> lastSeenIndex;
        int left = 0;
        int bestLength = 0;

        for (int right = 0; right < (int)s.size(); ++right) {
            char currentChar = s[right];
            if (lastSeenIndex.count(currentChar)) {
                left = max(left, lastSeenIndex[currentChar] + 1);
            }
            lastSeenIndex[currentChar] = right;
            bestLength = max(bestLength, right - left + 1);
        }

        return bestLength;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    assert(sol.lengthOfLongestSubstring("abcabcbb") == 3);

    // Test 2: Single repeated character
    assert(sol.lengthOfLongestSubstring("bbbbb") == 1);

    // Test 3: Empty string
    assert(sol.lengthOfLongestSubstring("") == 0);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : "abcabcbb"
 * Step 1: Expand until the first repeat is found.
 * Step 2: Move left to one position after the previous occurrence.
 * Step 3: Keep window characters unique while tracking the maximum length.
 * Output: 3
 *
 * WHAT TO SAY IN INTERVIEW:
 * "This is a classic variable-size sliding window. I maintain a valid window
 *  with no repeated characters and move the left boundary only when needed."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 20–25 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
