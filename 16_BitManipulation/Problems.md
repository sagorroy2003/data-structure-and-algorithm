# 16_BitManipulation — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Power of Two | Easy | LeetCode | Bit Trick | [LeetCode 231](https://leetcode.com/problems/power-of-two/) | 10 min | ☐ |
| 2 | Counting Bits | Easy | LeetCode | DP / Popcount | [LeetCode 338](https://leetcode.com/problems/counting-bits/) | 12 min | ☐ |
| 3 | Hamming Distance | Easy | LeetCode | XOR Counting | [LeetCode 461](https://leetcode.com/problems/hamming-distance/) | 11 min | ☐ |
| 4 | Single Number | Easy | LeetCode | XOR Cancellation | [LeetCode 136](https://leetcode.com/problems/single-number/) | 10 min | ☐ |
| 5 | Number of 1 Bits | Easy | LeetCode | Popcount / Brian Kernighan | [LeetCode 191](https://leetcode.com/problems/number-of-1-bits/) | 12 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Single Number III | Medium | LeetCode | Bit Partition | [LeetCode 260](https://leetcode.com/problems/single-number-iii/) | 23 min | ☐ |
| 2 | Gray Code | Medium | LeetCode | Bit Pattern | [LeetCode 89](https://leetcode.com/problems/gray-code/) | 21 min | ☐ |
| 3 | Reverse Bits | Medium | LeetCode | Bit Reversal | [LeetCode 190](https://leetcode.com/problems/reverse-bits/) | 20 min | ☐ |
| 4 | Bitwise AND of Range | Medium | LeetCode | Bit MSB | [LeetCode 201](https://leetcode.com/problems/bitwise-and-of-number-range/) | 24 min | ☐ |
| 5 | Maximum XOR of Array | Medium | LeetCode | Trie / Greedy | [LeetCode 421](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/) | 25 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Total Hamming Distance | Hard | LeetCode | Bit Counting | [LeetCode 477](https://leetcode.com/problems/total-hamming-distance/) | 38 min | ☐ |
| 2 | Trapping Rain Water II | Hard | LeetCode | Priority Queue (not bit, but complex) | [LeetCode 407](https://leetcode.com/problems/trapping-rain-water-ii/) | 42 min | ☐ |
| 3 | Maximal Rectangle | Hard | LeetCode | DP / Histogram (bit compression variant) | [LeetCode 85](https://leetcode.com/problems/maximal-rectangle/) | 40 min | ☐ |

---

## Notes
- **Power of 2 trick**: n & (n-1) == 0 and n > 0
- **XOR cancellation**: a ^ a = 0; useful for finding unpaired elements
- **Hamming distance**: Count differing bits using (a ^ b).popcount()
- **Gray code**: n ^ (n >> 1) generates nth element; minimal adjacent differences
- **Bit tricks are fast**: But readability sometimes trumps micro-optimization in interviews
