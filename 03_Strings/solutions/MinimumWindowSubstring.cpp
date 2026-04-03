/*
 * PROBLEM   : Minimum Window Substring
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/minimum-window-substring/
 * DIFFICULTY: Hard
 * PATTERN   : Sliding Window
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given two strings s and t, find the smallest substring of s that contains
 * every character of t, including multiplicity. Return the empty string if no
 * such window exists.
 *
 * CONSTRAINTS:
 * - 1 <= s.length, t.length <= 10^5
 * - Strings may contain ASCII characters in generalized variants
 *
 * EDGE CASES:
 * - No valid window exists
 * - Target string longer than source string
 * - Repeated characters in target
 * - Source and target are identical
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Check every substring and see whether it covers all characters in t.
// Time    : O(n^3) or worse depending on counting strategy
// Space   : O(1)
// Why bad : Far too slow for large strings.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    string minWindow(string s, string t) {
        if (t.size() > s.size()) {
            return "";
        }

        unordered_map<char, int> targetCount;
        for (char ch : t) {
            ++targetCount[ch];
        }

        int bestLeft = 0;
        int bestLength = INT_MAX;

        for (int left = 0; left < (int)s.size(); ++left) {
            unordered_map<char, int> currentCount;
            for (int right = left; right < (int)s.size(); ++right) {
                ++currentCount[s[right]];
                bool valid = true;
                for (auto &[ch, required] : targetCount) {
                    if (currentCount[ch] < required) {
                        valid = false;
                        break;
                    }
                }
                if (valid && right - left + 1 < bestLength) {
                    bestLength = right - left + 1;
                    bestLeft = left;
                }
            }
        }

        return bestLength == INT_MAX ? "" : s.substr(bestLeft, bestLength);
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Sliding Window
// Idea    : Expand to satisfy the target counts, then shrink greedily while the
//           window remains valid.
// Time    : O(n)
// Space   : O(1) for fixed ASCII range, otherwise O(k)
// ─────────────────────────────────────────────
class Solution {
public:
    string minWindow(string s, string t) {
        if (t.empty() || s.empty() || t.size() > s.size()) {
            return "";
        }

        array<int, 128> required{};
        for (char ch : t) {
            ++required[static_cast<unsigned char>(ch)];
        }

        int missing = (int)t.size();
        int left = 0;
        int bestLeft = 0;
        int bestLength = INT_MAX;

        for (int right = 0; right < (int)s.size(); ++right) {
            unsigned char rightChar = static_cast<unsigned char>(s[right]);
            if (required[rightChar] > 0) {
                --missing;
            }
            --required[rightChar];

            while (missing == 0) {
                if (right - left + 1 < bestLength) {
                    bestLength = right - left + 1;
                    bestLeft = left;
                }

                unsigned char leftChar = static_cast<unsigned char>(s[left]);
                ++required[leftChar];
                if (required[leftChar] > 0) {
                    ++missing;
                }
                ++left;
            }
        }

        return bestLength == INT_MAX ? "" : s.substr(bestLeft, bestLength);
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    assert(sol.minWindow("ADOBECODEBANC", "ABC") == "BANC");

    // Test 2: No valid window
    assert(sol.minWindow("a", "aa") == "");

    // Test 3: Identical strings
    assert(sol.minWindow("abc", "abc") == "abc");

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : s = "ADOBECODEBANC", t = "ABC"
 * Step 1: Expand the right boundary until all needed characters are present.
 * Step 2: Shrink the left boundary while keeping the window valid.
 * Step 3: Record the smallest valid window encountered.
 * Step 4: Final answer becomes "BANC".
 * Output: "BANC"
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I use a sliding window with frequency counts. First I expand until the
 *  window covers all required characters, then I shrink from the left to make
 *  the window minimal while preserving validity."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 35–45 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
