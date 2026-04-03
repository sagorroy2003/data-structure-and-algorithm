/*
 * PROBLEM   : Climbing Stairs
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/climbing-stairs/
 * DIFFICULTY: Easy
 * PATTERN   : Linear DP / Fibonacci
 * TARGET    : 10 minutes
 *
 * You are climbing a staircase with n steps.
 * Each time you can climb 1 or 2 steps.
 * In how many distinct ways can you climb to the top?
 *
 * Example: n = 3
 * Ways: [1,1,1], [1,2], [2,1] → 3 ways
 *
 * Example: n = 4
 * Ways: [1,1,1,1], [1,1,2], [1,2,1], [2,1,1], [2,2] → 5 ways
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE RECURSION (Exponential)
 * ──────────────────────────────────────────────
 * Base case: n <= 2 return n
 * Recursion: ways(n) = ways(n-1) + ways(n-2)
 * Time: O(2^n) exponential, recomputes same subproblems
 * Space: O(n) recursion stack
 *
 * Example: ways(4) = ways(3) + ways(2)
 *                  = (ways(2) + ways(1)) + 2
 *                  = (2 + 1) + 2 = 5
 */

/*
 * APPROACH 2: TOP-DOWN MEMOIZATION (Optimal Recursion)
 * ──────────────────────────────────────────────────────
 * Same recursion but cache results in map.
 * Time: O(n) — compute each subproblem once
 * Space: O(n) — memo map + recursion stack
 *
 * Cache prevents recomputation:
 * ways(n) = ways(n-1) + ways(n-2)
 * If ways(n-1) and ways(n-2) already computed, just look up.
 */

class Solution {
private:
    int climbHelper(int n, unordered_map<int, int>& memo) {
        if (n <= 2) return n;
        if (memo.find(n) != memo.end()) {
            return memo[n];
        }
        memo[n] = climbHelper(n - 1, memo) + climbHelper(n - 2, memo);
        return memo[n];
    }

public:
    int climbStairs(int n) {
        unordered_map<int, int> memo;
        return climbHelper(n, memo);
    }
};

/*
 * APPROACH 3: BOTTOM-UP DP (Optimal Iteration)
 * ──────────────────────────────────────────────
 * Build DP table iteratively from base cases.
 * Time: O(n) — iterate from 1 to n
 * Space: O(n) for DP array (can optimize to O(1) with two variables)
 *
 * dp[i] = number of ways to climb i steps
 * dp[1] = 1 (only one way: [1])
 * dp[2] = 2 (two ways: [1,1], [2])
 * dp[i] = dp[i-1] + dp[i-2]
 */

class SolutionIterative {
public:
    int climbStairs(int n) {
        if (n <= 2) return n;

        vector<int> dp(n + 1);
        dp[1] = 1;
        dp[2] = 2;

        for (int i = 3; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }

        return dp[n];
    }
};

/*
 * APPROACH 4: SPACE-OPTIMIZED (O(1) Extra Space)
 * ────────────────────────────────────────────────
 * Only need previous two values, not entire array.
 * Time: O(n)
 * Space: O(1) — just two variables
 *
 * Rolling window: keep track of dp[i-1] and dp[i-2]
 */

class SolutionOptimized {
public:
    int climbStairs(int n) {
        if (n <= 2) return n;

        int prev2 = 1;  // dp[1]
        int prev1 = 2;  // dp[2]

        for (int i = 3; i <= n; i++) {
            int curr = prev1 + prev2;
            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;
    SolutionIterative solIter;
    SolutionOptimized solOpt;

    // Test 1: Small example
    cout << "Test 1: n=3\n";
    cout << "  Memoization: " << sol.climbStairs(3) << " (expected 3)\n";
    cout << "  Iterative:   " << solIter.climbStairs(3) << " (expected 3)\n";
    cout << "  Optimized:   " << solOpt.climbStairs(3) << " (expected 3)\n";

    // Test 2: Another example
    cout << "Test 2: n=4\n";
    cout << "  Memoization: " << sol.climbStairs(4) << " (expected 5)\n";
    cout << "  Iterative:   " << solIter.climbStairs(4) << " (expected 5)\n";
    cout << "  Optimized:   " << solOpt.climbStairs(4) << " (expected 5)\n";

    // Test 3: Single step
    cout << "Test 3: n=1: " << sol.climbStairs(1) << " (expected 1)\n";

    // Test 4: Two steps
    cout << "Test 4: n=2: " << sol.climbStairs(2) << " (expected 2)\n";

    // Test 5: Larger
    cout << "Test 5: n=10: " << sol.climbStairs(10) << " (expected 89)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: n = 4
 *
 * Ways to climb 4 steps (1 or 2 steps per move):
 * [1,1,1,1], [1,1,2], [1,2,1], [2,1,1], [2,2]
 * Total: 5 ways
 *
 * DP Recurrence:
 * dp[1] = 1 (base case: [1])
 * dp[2] = 2 (base case: [1,1], [2])
 * dp[3] = dp[2] + dp[1] = 2 + 1 = 3
 *   (reach from step 2 with 1-step: [1,1,1], [2,1])
 *   (reach from step 1 with 2-step: [1,2])
 * dp[4] = dp[3] + dp[2] = 3 + 2 = 5 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong base case: Using dp[0]=0 instead of dp[1]=1, dp[2]=2
 * 2. Off-by-one: Starting loop at i=1 instead of i=3
 * 3. Not memoizing: Top-down without map = exponential time
 * 4. Integer overflow: For large n, sum can exceed int max
 * 5. Wrong recurrence: Using dp[i] = dp[i-1] * dp[i-2] (multiply instead of add)
 *
 * Key insight: This is Fibonacci! Climbing n steps with 1 or 2 steps per move
 * = number of ways to partition n into 1s and 2s = Fibonacci sequence!
 */
