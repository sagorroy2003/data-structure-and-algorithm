/*
 * PROBLEM   : Longest Substring Without Repeating Characters
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/longest-substring-without-repeating-characters/
 * DIFFICULTY: Medium
 * PATTERN   : Variable-Size Sliding Window with Hash Map
 * TARGET    : 22 minutes
 *
 * Given a string s, find the length of the longest substring without repeating characters.
 *
 * Example: s = "abcabcbb"
 * The longest substring without repeating characters is "abc" with length 3.
 *
 * Example: s = "bbbbb"
 * The answer is "b" with length 1.
 *
 * Example: s = "pwwkew"
 * The answer is "wke" with length 3.
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE (Check All Substrings)
 * ────────────────────────────────────────────────
 * For each starting position i and ending position j (i <= j),
 * check if substring has all unique characters.
 * Time: O(n^3) — O(n^2) substrings, O(n) to check each
 * Space: O(min(n, 26)) for character set
 *
 * Too slow!
 */

/*
 * APPROACH 2: VARIABLE-SIZE SLIDING WINDOW (Optimal)
 * ────────────────────────────────────────────────────
 * Key insight: Maintain window [left, right] with char frequency map.
 * Expand right. If we see repeated char, contract left until repeat gone.
 * Track maximum window size.
 *
 * Why it works:
 * - Expand right to include new characters
 * - If char repeats, move left to remove previous occurrence
 * - Window always has unique characters
 * - Each char added and removed once → O(n)
 *
 * Algorithm:
 * 1. Use unordered_map<char, int> to track last seen position (or frequency)
 * 2. For each right character:
 *    - If seen and in current window, move left past it
 *    - Update character position/frequency
 *    - Update max length
 *
 * Time: O(n) — each character processed twice (added, removed)
 * Space: O(min(n, 26)) — at most 26 characters
 *
 * Optimization: Use array[256] for ASCII or array[26] for lowercase
 */

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_map<char, int> char_index;  // Map char to its most recent index
        int max_length = 0;
        int left = 0;

        for (int right = 0; right < s.length(); right++) {
            char c = s[right];

            // If character seen before and still in current window
            if (char_index.find(c) != char_index.end() && char_index[c] >= left) {
                // Move left past the previous occurrence
                left = char_index[c] + 1;
            }

            // Update character's most recent index
            char_index[c] = right;

            // Update max length
            max_length = max(max_length, right - left + 1);
        }

        return max_length;
    }
};

/*
 * ALTERNATIVE: Using array for ASCII (Faster)
 */
class Solution2 {
public:
    int lengthOfLongestSubstring(string s) {
        int char_index[256];
        fill(char_index, char_index + 256, -1);

        int max_length = 0;
        int left = 0;

        for (int right = 0; right < s.length(); right++) {
            char c = s[right];

            // If character in current window, move left
            if (char_index[(int)c] >= left) {
                left = char_index[(int)c] + 1;
            }

            char_index[(int)c] = right;
            max_length = max(max_length, right - left + 1);
        }

        return max_length;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    cout << "Test 1: \"abcabcbb\": " << sol.lengthOfLongestSubstring("abcabcbb") << " (expected 3)\n";

    // Test 2: All repeating
    cout << "Test 2: \"bbbbb\": " << sol.lengthOfLongestSubstring("bbbbb") << " (expected 1)\n";

    // Test 3: Mixed example
    cout << "Test 3: \"pwwkew\": " << sol.lengthOfLongestSubstring("pwwkew") << " (expected 3)\n";

    // Test 4: Empty string
    cout << "Test 4: \"\": " << sol.lengthOfLongestSubstring("") << " (expected 0)\n";

    // Test 5: All unique
    cout << "Test 5: \"abcdefg\": " << sol.lengthOfLongestSubstring("abcdefg") << " (expected 7)\n";

    // Test 6: Single character
    cout << "Test 6: \"a\": " << sol.lengthOfLongestSubstring("a") << " (expected 1)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: s = "abcabcbb"
 * Indices:  01234567
 *
 * right=0, c='a': char_index['a']=0, left=0, length=1, max=1
 * right=1, c='b': char_index['b']=1, left=0, length=2, max=2
 * right=2, c='c': char_index['c']=2, left=0, length=3, max=3
 * right=3, c='a': char_index['a']=0 >= left (0), left=0+1=1
 *                 char_index['a']=3, left=1, length=2 (bca), max=3
 * right=4, c='b': char_index['b']=1 >= left (1), left=1+1=2
 *                 char_index['b']=4, left=2, length=2 (cab), max=3
 * right=5, c='c': char_index['c']=2 >= left (2), left=2+1=3
 *                 char_index['c']=5, left=3, length=2 (abc), max=3
 * right=6, c='b': char_index['b']=4 >= left (3), left=4+1=5
 *                 char_index['b']=6, left=5, length=1 (b), max=3
 * right=7, c='b': char_index['b']=6 >= left (5), left=6+1=7
 *                 char_index['b']=7, left=7, length=0 (empty), max=3
 *
 * Result: 3 (substring "abc") ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Not tracking character position: Using just count loses which char repeats
 * 2. Forgetting condition char in window: char_index[c] >= left critical
 * 3. Wrong left update: Should be char_index[c] + 1, not char_index[c]
 * 4. Not comparing before moving left: Could move left backwards (impossible)
 * 5. Using -1 vs 0 in initialization: Matters for left >= comparison
 * 6. Wrong length formula: Should be right - left + 1, not right - left
 * 7. Resetting char_index inside loop: Should only update, never clear
 *
 * Key insight: Variable-size window shrinks left to maintain uniqueness.
 * Each character's position tracked; if we see it again, skip to past its occurrence.
 * O(n) because each index processed as left or right pointer exactly once!
 */
