/*
 * PROBLEM   : Valid Parentheses
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/valid-parentheses/
 * DIFFICULTY: Easy
 * PATTERN   : Stack
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given a string containing parentheses characters, determine whether the
 * brackets are correctly closed and properly nested.
 *
 * CONSTRAINTS:
 * - 1 <= s.length <= 10^4
 * - s contains only parentheses characters
 *
 * EDGE CASES:
 * - Empty string in generalized variants
 * - Odd-length string
 * - Closing bracket before any opening bracket
 * - Mixed types of brackets
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Repeatedly remove valid pairs until no more changes occur.
// Time    : O(n^2)
// Space   : O(n)
// Why bad : Inefficient and awkward to reason about.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    bool isValid(string s) {
        bool changed = true;
        while (changed) {
            changed = false;
            string next;
            for (int index = 0; index < (int)s.size(); ++index) {
                if (index + 1 < (int)s.size()) {
                    string pair = s.substr(index, 2);
                    if (pair == "()" || pair == "[]" || pair == "{}") {
                        ++index;
                        changed = true;
                        continue;
                    }
                }
                next.push_back(s[index]);
            }
            s = next;
        }
        return s.empty();
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Stack
// Idea    : Push opening brackets and match them when a closing bracket appears.
// Time    : O(n)
// Space   : O(n)
// ─────────────────────────────────────────────
class Solution {
public:
    bool isValid(string s) {
        stack<char> bracketStack;

        for (char ch : s) {
            if (ch == '(' || ch == '[' || ch == '{') {
                bracketStack.push(ch);
            } else {
                if (bracketStack.empty()) {
                    return false;
                }
                char top = bracketStack.top();
                bracketStack.pop();

                if ((ch == ')' && top != '(') ||
                    (ch == ']' && top != '[') ||
                    (ch == '}' && top != '{')) {
                    return false;
                }
            }
        }

        return bracketStack.empty();
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    assert(sol.isValid("()[]{}") == true);

    // Test 2: Invalid nesting
    assert(sol.isValid("(]") == false);

    // Test 3: Empty string in generalized usage
    assert(sol.isValid("") == true);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : "{[()]}"
 * Step 1: Push '{', push '[', push '('
 * Step 2: Read ')', match with '('
 * Step 3: Read ']', match with '['
 * Step 4: Read '}', match with '{'
 * Output: true
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I use a stack because opening brackets must be matched in reverse order of
 *  arrival. Each closing bracket must correspond to the most recent unmatched
 *  opening bracket."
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
