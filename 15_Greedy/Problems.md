# 15_Greedy — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Assign Cookies | Easy | LeetCode | Greedy Matching | [LeetCode 455](https://leetcode.com/problems/assign-cookies/) | 11 min | ☐ |
| 2 | Lemonade Change | Easy | LeetCode | Greedy Change Making | [LeetCode 860](https://leetcode.com/problems/lemonade-change/) | 12 min | ☐ |
| 3 | Candy | Easy | LeetCode | Two-Pass Greedy | [LeetCode 135](https://leetcode.com/problems/candy/) | 13 min | ☐ |
| 4 | Best Time to Buy and Sell Stock II | Easy | LeetCode | Peak Valley Greedy | [LeetCode 122](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/) | 10 min | ☐ |
| 5 | Container With Most Water | Easy | LeetCode | Two-Pointer Greedy | [LeetCode 11](https://leetcode.com/problems/container-with-most-water/) | 14 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Interval Scheduling / Meeting Rooms II | Medium | LeetCode | Interval Greedy | [LeetCode 253](https://leetcode.com/problems/meeting-rooms-ii/) | 22 min | ☐ |
| 2 | Jump Game II | Medium | LeetCode | Greedy Jump | [LeetCode 45](https://leetcode.com/problems/jump-game-ii/) | 21 min | ☐ |
| 3 | Reorganize String | Medium | LeetCode | Heap/Greedy Alternating | [LeetCode 767](https://leetcode.com/problems/reorganize-string/) | 23 min | ☐ |
| 4 | GasStation | Medium | LeetCode | Greedy Accumulation | [LeetCode 134](https://leetcode.com/problems/gas-station/) | 24 min | ☐ |
| 5 | Task Scheduler | Medium | LeetCode | Greedy Interval Filling | [LeetCode 621](https://leetcode.com/problems/task-scheduler/) | 23 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Minimum Number of Arrows to Burst Balloons | Hard | LeetCode | Interval Greedy | [LeetCode 452](https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/) | 38 min | ☐ |
| 2 | IPO (Capital & Projects) | Hard | LeetCode | Sorting + Greedy | [LeetCode 502](https://leetcode.com/problems/ipo/) | 40 min | ☐ |
| 3 | Maximum Performance of a Team | Hard | LeetCode | Heap + Greedy | [LeetCode 1383](https://leetcode.com/problems/maximum-performance-of-a-team/) | 42 min | ☐ |

---

## Notes
- **Activity Selection**: Sort by end time, greedily pick non-conflicting activities
- **Interval Scheduling**: Sort by start, merge overlapping intervals, handle edge cases
- **Greedy Choice Property**: Always provable via exchange argument—swap greedy choice with optimal, show no loss
- **Two-pass Greedy**: Left-to-right + right-to-left passes capture dependencies from both directions (Candy problem)
