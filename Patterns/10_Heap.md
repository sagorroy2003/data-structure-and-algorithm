# Heap

## When to Use
- Repeated access to min/max element
- Top-k queries
- Streaming median or dynamic order statistics

## STL Notes
- Max heap: priority_queue<int>
- Min heap: priority_queue<int, vector<int>, greater<int>>

## Common Patterns
- Keep min-heap of size k for top-k largest
- Two heaps for median (max left, min right)
- Greedy with heap for best available choice

## Classic Problems
- Kth Largest Element
- Top K Frequent Elements
- Find Median from Data Stream

## Pitfalls
- Comparator mistakes
- Forgetting rebalance in two-heap approach
- Pushing all elements when only size-k heap needed
