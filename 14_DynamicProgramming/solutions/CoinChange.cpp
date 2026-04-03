/*
 * PROBLEM   : Coin Change
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/coin-change/
 * DIFFICULTY: Medium
 * PATTERN   : Unbounded Knapsack / Min Coins
 * TARGET    : 21 minutes
 *
 * Given an array of coin denominations and an amount,
 * return the fewest number of coins needed to make that amount.
 * Return -1 if impossible.
 *
 * Example: coins = [1, 2, 5], amount = 5
 * Answer: 1 coin (one 5-coin)
 *
 * Example: coins = [2], amount = 3
 * Answer: -1 (impossible)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE (Exponential)
 * ──────────────────────────────────────
 * For each coin, try using it and recurse on remaining amount.
 * Base cases: amount == 0 → 0 coins, amount < 0 → impossible
 * Time: O(amount^coins) — exponential tree
 * Space: O(amount) recursion stack
 */

/*
 * APPROACH 2: BOTTOM-UP DP (Optimal)
 * ────────────────────────────────────
 * dp[i] = minimum coins needed to make amount i
 *
 * Recurrence:
 * dp[0] = 0 (0 coins for 0 amount)
 * dp[i] = min(dp[i - coin] + 1) for all coins where coin <= i
 *
 * Algorithm:
 * 1. Initialize dp[0] = 0, all others = ∞
 * 2. For each amount from 1 to target:
 *    For each coin:
 *      If coin <= amount: dp[amount] = min(dp[amount], dp[amount - coin] + 1)
 * 3. Return dp[target] if not ∞, else -1
 *
 * Time: O(amount * coins) — iterate amounts and for each try all coins
 * Space: O(amount) for DP array
 *
 * Why this ordering? We build up from smaller amounts to larger.
 * When computing dp[i], all dp[j] for j < i are already computed.
 */

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        // dp[i] = min coins needed for amount i
        vector<int> dp(amount + 1, INT_MAX);
        dp[0] = 0;  // Base case: 0 coins for 0 amount

        // Build up from amount 1 to target amount
        for (int i = 1; i <= amount; i++) {
            // Try each coin
            for (int coin : coins) {
                if (coin <= i && dp[i - coin] != INT_MAX) {
                    dp[i] = min(dp[i], dp[i - coin] + 1);
                }
            }
        }

        return dp[amount] == INT_MAX ? -1 : dp[amount];
    }
};

/*
 * ALTERNATIVE APPROACH 3: TOP-DOWN MEMOIZATION
 * ───────────────────────────────────────────────
 * Recursive with memoization: for each amount, try each coin.
 * Time: O(amount * coins)
 * Space: O(amount) memo + recursion stack
 */

class SolutionMemo {
private:
    int helper(vector<int>& coins, int amount, unordered_map<int, int>& memo) {
        if (amount == 0) return 0;
        if (amount < 0) return -1;

        if (memo.find(amount) != memo.end()) {
            return memo[amount];
        }

        int minCoins = INT_MAX;
        for (int coin : coins) {
            int result = helper(coins, amount - coin, memo);
            if (result >= 0) {
                minCoins = min(minCoins, result + 1);
            }
        }

        memo[amount] = (minCoins == INT_MAX) ? -1 : minCoins;
        return memo[amount];
    }

public:
    int coinChange(vector<int>& coins, int amount) {
        unordered_map<int, int> memo;
        return helper(coins, amount, memo);
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;
    SolutionMemo solMemo;

    // Test 1: Example with solution
    vector<int> coins1 = {1, 2, 5};
    cout << "Test 1 (DP):   coins=[1,2,5], amount=5: " << sol.coinChange(coins1, 5) << " (expected 1)\n";
    cout << "Test 1 (Memo): " << solMemo.coinChange(coins1, 5) << " (expected 1)\n";

    // Test 2: Example impossible
    vector<int> coins2 = {2};
    cout << "Test 2: coins=[2], amount=3: " << sol.coinChange(coins2, 3) << " (expected -1)\n";

    // Test 3: Zero amount
    vector<int> coins3 = {1, 2};
    cout << "Test 3: amount=0: " << sol.coinChange(coins3, 0) << " (expected 0)\n";

    // Test 4: Using multiple coins
    vector<int> coins4 = {1, 2, 5};
    cout << "Test 4: coins=[1,2,5], amount=12: " << sol.coinChange(coins4, 12) << " (expected 3) [5+5+2]\n";

    // Test 5: Single coin
    vector<int> coins5 = {10};
    cout << "Test 5: coins=[10], amount=50: " << sol.coinChange(coins5, 50) << " (expected 5)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: coins = [1, 2, 5], amount = 5
 *
 * DP Table Build:
 * dp[0] = 0 (base case)
 * dp[1] = min(dp[0] + 1) = 1 (use coin 1)
 * dp[2] = min(dp[1] + 1, dp[0] + 1) = 1 (use coin 2)
 * dp[3] = min(dp[2] + 1, dp[1] + 1) = 2 (use coin 1 or 2)
 * dp[4] = min(dp[3] + 1, dp[2] + 1) = 2 (use coin 2)
 * dp[5] = min(dp[4] + 1, dp[3] + 1, dp[0] + 1)
 *       = min(3, 3, 1) = 1 (use coin 5) ✓
 *
 * Result: dp[5] = 1 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong recurrence: Using dp[amount] = dp[amount-coin] (no +1)
 *    → Would get 0 for all amounts
 * 2. INT_MAX overflow: min(INT_MAX, x+1) overflows
 *    → Must check dp[i-coin] != INT_MAX before adding
 * 3. Wrong loop order: Iterating coins first, then amounts
 *    → Correct to iterate amounts first (builds up dependency)
 * 4. Not initializing to infinity: Skipping dp[1..n] = INT_MAX
 *    → Would use 0 as default, giving wrong results
 * 5. Off-by-one: Using dp[amount+1] incorrectly sized
 *
 * Key insight: Unbounded knapsack allows coin reuse.
 * Iterate amounts bottom-up, trying all coins at each step!
 */
