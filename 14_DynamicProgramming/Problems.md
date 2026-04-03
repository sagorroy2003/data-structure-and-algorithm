# 14_DynamicProgramming — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Climbing Stairs | Easy | LeetCode | Linear DP | [LeetCode 70](https://leetcode.com/problems/climbing-stairs/) | 10 min | ☐ |
| 2 | Best Time to Buy and Sell Stock | Easy | LeetCode | Tracking Min/Max | [LeetCode 121](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | 11 min | ☐ |
| 3 | Maximum Subarray (Kadane) | Easy | LeetCode | Prefix Sum / Linear DP | [LeetCode 53](https://leetcode.com/problems/maximum-subarray/) | 12 min | ☐ |
| 4 | House Robber | Easy | LeetCode | Linear DP (Rob/Skip) | [LeetCode 198](https://leetcode.com/problems/house-robber/) | 11 min | ☐ |
| 5 | Number of 1 Bits | Easy | LeetCode | Bit DP | [LeetCode 191](https://leetcode.com/problems/number-of-1-bits/) | 10 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Coin Change | Medium | LeetCode | Unbounded Knapsack | [LeetCode 322](https://leetcode.com/problems/coin-change/) | 21 min | ☐ |
| 2 | Unique Paths | Medium | LeetCode | 2D Grid DP | [LeetCode 62](https://leetcode.com/problems/unique-paths/) | 19 min | ☐ |
| 3 | Longest Increasing Subsequence | Medium | LeetCode | O(n log n) w/ Binary Search | [LeetCode 300](https://leetcode.com/problems/longest-increasing-subsequence/) | 22 min | ☐ |
| 4 | Edit Distance (Levenshtein) | Medium | LeetCode | String DP | [LeetCode 72](https://leetcode.com/problems/edit-distance/) | 24 min | ☐ |
| 5 | Partition Equal Subset Sum | Medium | LeetCode | 0/1 Knapsack Variant | [LeetCode 416](https://leetcode.com/problems/partition-equal-subset-sum/) | 23 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Burst Balloons | Hard | LeetCode | Interval DP | [LeetCode 312](https://leetcode.com/problems/burst-balloons/) | 38 min | ☐ |
| 2 | Wildcard Matching | Hard | LeetCode | String DP w/ * and ? | [LeetCode 44](https://leetcode.com/problems/wildcard-matching/) | 40 min | ☐ |
| 3 | Longest Common Subsequence + Merge | Hard | LeetCode | String/Merge DP | [LeetCode 1143](https://leetcode.com/problems/longest-common-subsequence/) | 42 min | ☐ |

---

## Notes
- **Linear DP**: dp[i] depends on dp[i-1], dp[i-2], ... (Fibonacci, climbing stairs, robbers)
- **Grid DP**: dp[i][j] depends on dp[i-1][j], dp[i][j-1], ... (unique paths, min path sum)
- **Knapsack**: dp[w] = max value achievable with capacity w; iterate items then weights
- **String DP**: dp[i][j] on substrings s1[0..i), s2[0..j); transitions handle match/mismatch/insert/delete/replace
