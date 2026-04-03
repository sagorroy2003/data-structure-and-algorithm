# 12_Heaps — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Last Stone Game | Easy | LeetCode | Max-Heap Simulation | [LeetCode 1046](https://leetcode.com/problems/last-stone-game/) | 12 min | ☐ |
| 2 | K Closest Points to Origin | Easy | LeetCode | Min-Heap/Sort | [LeetCode 973](https://leetcode.com/problems/k-closest-points-to-origin/) | 13 min | ☐ |
| 3 | Min Cost to Connect Ropes | Easy | LeetCode | Greedy Min-Heap | [LeetCode 1167](https://leetcode.com/problems/minimum-cost-to-connect-ropes/) | 11 min | ☐ |
| 4 | Majority Element | Easy | LeetCode | Frequency Heap | [LeetCode 169](https://leetcode.com/problems/majority-element/) | 10 min | ☐ |
| 5 | Top K Frequent Elements | Easy | LeetCode | Min-Heap of Size K | [LeetCode 347](https://leetcode.com/problems/top-k-frequent-elements/) | 14 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Kth Largest Element in Array | Medium | LeetCode | Min-Heap (Size K) | [LeetCode 215](https://leetcode.com/problems/kth-largest-element-in-an-array/) | 20 min | ☐ |
| 2 | Merge K Sorted Lists | Medium | LeetCode | Min-Heap + Nodes | [LeetCode 23](https://leetcode.com/problems/merge-k-sorted-lists/) | 22 min | ☐ |
| 3 | Reorganize String | Medium | LeetCode | Max-Heap + Greedy | [LeetCode 767](https://leetcode.com/problems/reorganize-string/) | 23 min | ☐ |
| 4 | Ugly Number II | Medium | LeetCode | Min-Heap DFS | [LeetCode 264](https://leetcode.com/problems/ugly-number-ii/) | 21 min | ☐ |
| 5 | IPO (Maximum Capital) | Medium | LeetCode | Sorting + Min-Heap | [LeetCode 502](https://leetcode.com/problems/ipo/) | 24 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Find Median from Data Stream | Hard | LeetCode | Two Heaps | [LeetCode 295](https://leetcode.com/problems/find-the-median-of-a-data-stream/) | 38 min | ☐ |
| 2 | Sliding Window Median | Hard | LeetCode | Heap + Lazy Deletion | [LeetCode 480](https://leetcode.com/problems/sliding-window-median/) | 40 min | ☐ |
| 3 | Trapping Rain Water II | Hard | LeetCode | Min-Heap + BFS | [LeetCode 407](https://leetcode.com/problems/trapping-rain-water-ii/) | 42 min | ☐ |

---

## Notes
- **Top K pattern**: Use min-heap of size k for k largest; max-heap for k smallest
- **Two-heap pattern**: Maintain max-heap for left half, min-heap for right half; balance on each insert
- **Greedy + Heap**: Many problems combine greedy selection with heap ordering
- **Heap vs Sort trade-off**: If k << n, heap is better; rebuild for new k values
