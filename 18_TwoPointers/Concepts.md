# 18_TwoPointers

## Concepts

### Definition
**Two Pointers** is a technique where two indices traverse data (usually arrays/strings) in a coordinated way to reduce time complexity from O(n^2) to O(n) in many problems.

Pointers may move:
- Toward each other (opposite direction)
- In the same direction (fast/slow)
- At different speeds (cycle detection)

### Core Pointer Styles
```
Style                          Typical Use
────────────────────────────────────────────────────────────
Opposite direction             Sorted array pair sum, container area
Same direction                 Remove duplicates, partitioning
Fast and slow                  Cycle detection, middle of linked list
Multiple windows               Merge-like processing
```

### Common Patterns
```
Pattern                         Problem Family
────────────────────────────────────────────────────────────
Two Sum in sorted array         Pair search with target
Container with most water       Max area with width/height tradeoff
Trapping rain water             Accumulated boundaries from both sides
Remove duplicates in-place      Stable compression in sorted arrays
3Sum / 4Sum                     Sort + fix one + two pointers
Palindrome check                String inward scan
```

### Why It Works
1. **Monotonic movement**: Pointers only move forward/backward once
2. **Sorted structure leverage**: Comparisons tell which pointer to move
3. **No reprocessing**: Each element touched limited times
4. **Invariant maintenance**: Window/region meaning stays valid

### Complexity Budget
```
Sorted array + two pointers      O(n)
Sort + two pointers              O(n log n) + O(n) = O(n log n)
Nested two pointers (3Sum)       O(n^2)
```

### Decision Rules (Opposite Direction)
For sorted arrays with pointers left, right:
- If sum < target: increase left
- If sum > target: decrease right
- If sum == target: record answer, move pointers

Reason: In sorted order, increasing left increases sum; decreasing right decreases sum.

### Fast/Slow Pattern Notes
- `slow` marks write position or previous valid state
- `fast` scans all elements
- Great for in-place dedup/compaction

### Common Mistakes
1. Moving wrong pointer after comparison
2. Forgetting sorted precondition (for pair-sum logic)
3. Infinite loops (`while (left <= right)` misuse)
4. Missing duplicate skipping in 3Sum/4Sum
5. Off-by-one boundaries on loop conditions
6. Overwriting values in fast/slow compaction
7. Confusing sliding window with two pointers (related but not identical)

### Interview Tips
1. State the invariant before coding
2. Clarify if input is sorted
3. Explain pointer movement logic with monotonic reasoning
4. Check edge cases: empty, one element, all duplicates
5. Practice duplicate handling for 3Sum and kSum
6. Mention complexity improvement from O(n^2) to O(n)
7. Keep code branch-simple; pointer bugs are common

### Interview Patterns by Difficulty
**Easy**: Two Sum II, valid palindrome, remove duplicates from sorted array  
**Medium**: Container with most water, 3Sum, sort colors  
**Hard**: Trapping rain water, 4Sum, shortest subarray constraints with hybrid methods
