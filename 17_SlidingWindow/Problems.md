# 17_SlidingWindow — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Max Consecutive Ones | Easy | LeetCode | Fixed Window Variant | [LeetCode 485](https://leetcode.com/problems/max-consecutive-ones/) | 10 min | ☐ |
| 2 | Maximum Average Subarray I | Easy | LeetCode | Fixed-Size Window | [LeetCode 643](https://leetcode.com/problems/maximum-average-subarray-i/) | 12 min | ☐ |
| 3 | Longest Continuous Increasing Subsequence | Easy | LeetCode | Variable Window | [LeetCode 674](https://leetcode.com/problems/longest-continuous-increasing-subsequence/) | 11 min | ☐ |
| 4 | Repeated Substring Pattern | Easy | LeetCode | Window / String | [LeetCode 459](https://leetcode.com/problems/repeated-substring-pattern/) | 13 min | ☐ |
| 5 | Contains Duplicate II | Easy | LeetCode | Variable Window Set | [LeetCode 219](https://leetcode.com/problems/contains-duplicate-ii/) | 12 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Longest Substring Without Repeating | Medium | LeetCode | Variable Window Map | [LeetCode 3](https://leetcode.com/problems/longest-substring-without-repeating-characters/) | 22 min | ☐ |
| 2 | Minimum Window Substring | Medium | LeetCode | Variable Window Shrink | [LeetCode 76](https://leetcode.com/problems/minimum-window-substring/) | 25 min | ☐ |
| 3 | Longest Substring with At Most K Distinct | Medium | LeetCode | Variable Window Constraint | [LeetCode 340](https://leetcode.com/problems/longest-substring-with-at-most-k-distinct-characters/) | 23 min | ☐ |
| 4 | Sliding Window Maximum | Medium | LeetCode | Fixed Window / Deque | [LeetCode 239](https://leetcode.com/problems/sliding-window-maximum/) | 24 min | ☐ |
| 5 | Permutation in String | Medium | LeetCode | Variable Window Freq | [LeetCode 567](https://leetcode.com/problems/permutation-in-string/) | 21 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Sliding Window Median | Hard | LeetCode | Window Deque / Multiset | [LeetCode 480](https://leetcode.com/problems/sliding-window-median/) | 40 min | ☐ |
| 2 | Substring with Concatenation of All Words | Hard | LeetCode | Window Word Freq | [LeetCode 30](https://leetcode.com/problems/substring-with-concatenation-of-all-words/) | 42 min | ☐ |
| 3 | Minimum Window Substring Variant | Hard | LeetCode | Two-Pass / Complex | [LeetCode 727](https://leetcode.com/problems/minimum-distance-between-bst-nodes/) | 41 min | ☐ |

---

## Notes
- **Fixed-size window**: Constant k elements; slide with sum/hash updates
- **Variable-size window**: Expand right for inclusion, shrink left for constraint satisfaction
- **Always O(n)**: Each pointer (left, right) crosses array once, amortized
- **Frequency map essential**: Track character/element counts for "k distinct", "all chars", "permutation"
- **Deque for max/min**: Efficient tracking of extrema across windows
