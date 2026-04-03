/*
 * PROBLEM   : Generate Parentheses
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/generate-parentheses/
 * DIFFICULTY: Medium
 * PATTERN   : Backtracking
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given n pairs of parentheses, generate all valid combinations of balanced
 * parentheses.
 *
 * CONSTRAINTS:
 * - 1 <= n <= 8
 *
 * EDGE CASES:
 * - n = 1
 * - n = 2 or 3
 * - Large n (8)
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Generate all 2^(2n) strings and filter valid ones.
// Time    : O(2^(2n) * n)
// Space   : O(n)
// Why bad : Generates many invalid strings.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
private:
    void generateAll(int n, int currentLength, string current, vector<string>& result) {
        if (currentLength == 2 * n) {
            if (isValid(current)) {
                result.push_back(current);
            }
            return;
        }
        generateAll(n, currentLength + 1, current + "(", result);
        generateAll(n, currentLength + 1, current + ")", result);
    }

    bool isValid(const string& s) {
        int balance = 0;
        for (char ch : s) {
            if (ch == '(') ++balance;
            else --balance;
            if (balance < 0) return false;
        }
        return balance == 0;
    }

public:
    vector<string> generateParenthesis(int n) {
        vector<string> result;
        generateAll(n, 0, "", result);
        return result;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Backtracking with Pruning
// Idea    : Only add opening brackets if we haven't used n of them.
//           Only add closing brackets if they don't exceed opening ones.
// Time    : O(Catalan(n) * n)
// Space   : O(n)
// ─────────────────────────────────────────────
class Solution {
private:
    void backtrack(int openCount, int closeCount, int maxPairs, string currentSequence, vector<string>& result) {
        if (currentSequence.size() == 2 * maxPairs) {
            result.push_back(currentSequence);
            return;
        }

        if (openCount < maxPairs) {
            backtrack(openCount + 1, closeCount, maxPairs, currentSequence + "(", result);
        }

        if (closeCount < openCount) {
            backtrack(openCount, closeCount + 1, maxPairs, currentSequence + ")", result);
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        vector<string> result;
        backtrack(0, 0, n, "", result);
        return result;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: n = 1
    vector<string> result1 = sol.generateParenthesis(1);
    assert(result1.size() == 1);
    assert(result1[0] == "()");

    // Test 2: n = 2
    vector<string> result2 = sol.generateParenthesis(2);
    assert(result2.size() == 2);

    // Test 3: n = 3
    vector<string> result3 = sol.generateParenthesis(3);
    assert(result3.size() == 5);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : n = 2
 * Step 1: Start with openCount=0, closeCount=0
 * Step 2: Add '(' -> openCount=1, closeCount=0
 * Step 3: Can add '(' -> openCount=2, closeCount=0
 * Step 4: Can only add ')' -> openCount=2, closeCount=1
 * Step 5: Continue adding ')' and backtracking
 * Output: ["(())", "()()"]
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I build valid sequences incrementally using backtracking. I only add an
 *  opening bracket if we have not used n yet; I only add a closing bracket if
 *  it won't exceed the number of opening brackets already placed."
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
