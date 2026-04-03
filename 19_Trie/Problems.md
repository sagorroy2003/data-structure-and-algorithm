# 19_Trie - Problems

## EASY (10-15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | Time | Done |
|---|---------|------------|----------|---------|------|------|------|
| 1 | Implement Trie (Prefix Tree) | Easy | LeetCode | Basic Trie Ops | [LeetCode 208](https://leetcode.com/problems/implement-trie-prefix-tree/) | 14 min | ☐ |
| 2 | Longest Common Prefix | Easy | LeetCode | Prefix Processing | [LeetCode 14](https://leetcode.com/problems/longest-common-prefix/) | 11 min | ☐ |
| 3 | Search Insert Position | Easy | LeetCode | Prefix-ish Binary Search | [LeetCode 35](https://leetcode.com/problems/search-insert-position/) | 10 min | ☐ |
| 4 | Check If a Word Occurs As Prefix | Easy | LeetCode | Prefix Match | [LeetCode 1455](https://leetcode.com/problems/check-if-a-word-occurs-as-a-prefix-of-any-word-in-a-sentence/) | 10 min | ☐ |
| 5 | Count Prefixes of a Given String | Easy | LeetCode | Prefix Count | [LeetCode 2255](https://leetcode.com/problems/count-prefixes-of-a-given-string/) | 12 min | ☐ |

## MEDIUM (20-25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | Time | Done |
|---|---------|------------|----------|---------|------|------|------|
| 1 | Design Add and Search Words Data Structure | Medium | LeetCode | Trie + DFS Wildcard | [LeetCode 211](https://leetcode.com/problems/design-add-and-search-words-data-structure/) | 24 min | ☐ |
| 2 | Replace Words | Medium | LeetCode | Trie Prefix Replace | [LeetCode 648](https://leetcode.com/problems/replace-words/) | 22 min | ☐ |
| 3 | Search Suggestions System | Medium | LeetCode | Trie + Top-K Prefix | [LeetCode 1268](https://leetcode.com/problems/search-suggestions-system/) | 25 min | ☐ |
| 4 | Map Sum Pairs | Medium | LeetCode | Trie + Prefix Aggregation | [LeetCode 677](https://leetcode.com/problems/map-sum-pairs/) | 23 min | ☐ |
| 5 | Implement Magic Dictionary | Medium | LeetCode | Trie + 1-char diff | [LeetCode 676](https://leetcode.com/problems/implement-magic-dictionary/) | 24 min | ☐ |

## HARD (35-45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | Time | Done |
|---|---------|------------|----------|---------|------|------|------|
| 1 | Word Search II | Hard | LeetCode | Trie + Backtracking | [LeetCode 212](https://leetcode.com/problems/word-search-ii/) | 42 min | ☐ |
| 2 | Stream of Characters | Hard | LeetCode | Reversed Trie | [LeetCode 1032](https://leetcode.com/problems/stream-of-characters/) | 40 min | ☐ |
| 3 | Maximum XOR of Two Numbers in an Array | Hard | LeetCode | Bitwise Trie | [LeetCode 421](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/) | 41 min | ☐ |

---

## Notes
- Trie excels at prefix queries and shared-prefix storage.
- Use `isEnd` to separate full-word search from prefix search.
- For wildcard queries, DFS over all valid children.
- For grid word search, Trie-based pruning is crucial for speed.
