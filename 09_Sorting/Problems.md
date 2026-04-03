# 09_Sorting — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Merge Sorted Array | Easy | LeetCode | Two Pointers + Merge | [LeetCode 88](https://leetcode.com/problems/merge-sorted-array/) | 12 min | ☐ |
| 2 | Sort Array by Parity | Easy | LeetCode | In-place Partition | [LeetCode 905](https://leetcode.com/problems/sort-array-by-parity/) | 10 min | ☐ |
| 3 | Relative Sort Array | Easy | LeetCode | Counting Sort | [LeetCode 1122](https://leetcode.com/problems/relative-sort-array/) | 12 min | ☐ |
| 4 | Intersection of Two Arrays II | Easy | LeetCode | Sort + Two Pointers | [LeetCode 350](https://leetcode.com/problems/intersection-of-two-arrays-ii/) | 13 min | ☐ |
| 5 | Maximum Gap | Easy | LeetCode | Bucket Sort Intro | [LeetCode 164](https://leetcode.com/problems/maximum-gap/) | 15 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Largest Number | Medium | LeetCode | Custom Comparator | [LeetCode 179](https://leetcode.com/problems/largest-number/) | 22 min | ☐ |
| 2 | Sort Colors | Medium | LeetCode | Counting/Partition | [LeetCode 75](https://leetcode.com/problems/sort-colors/) | 20 min | ☐ |
| 3 | K Closest Points to Origin | Medium | LeetCode | Heap/Partial Sort | [LeetCode 973](https://leetcode.com/problems/k-closest-points-to-origin/) | 23 min | ☐ |
| 4 | Merge Intervals | Medium | LeetCode | Sort + Merge | [LeetCode 56](https://leetcode.com/problems/merge-intervals/) | 21 min | ☐ |
| 5 | First Missing Positive | Medium | LeetCode | In-place Bucketing | [LeetCode 41](https://leetcode.com/problems/first-missing-positive/) | 24 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Merge k Sorted Lists | Hard | LeetCode | Heap + Merge | [LeetCode 23](https://leetcode.com/problems/merge-k-sorted-lists/) | 38 min | ☐ |
| 2 | Top K Frequent Elements | Hard | LeetCode | Heap/Bucket Sort | [LeetCode 347](https://leetcode.com/problems/top-k-frequent-elements/) | 40 min | ☐ |
| 3 | Median of Data Stream | Hard | LeetCode | Two Heaps | [LeetCode 295](https://leetcode.com/problems/find-the-median-of-a-data-stream/) | 42 min | ☐ |

---

## Notes
- **Top K Pattern**: Use min-heap (size k) for top K largest; max-heap for top K smallest
- **Counting Sort**: Best when range is small; avoid if range >> n
- **Merge Pattern**: After sort, merge overlapping intervals using a single pass
- **Custom Comparators**: Test with equal elements to ensure correctness
