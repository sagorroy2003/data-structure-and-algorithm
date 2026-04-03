# 17_SlidingWindow

## Concepts

### Definition
**Sliding Window** is a technique for solving substring/subarray problems efficiently.
Maintain a window [left, right] that slides over the input. Expand right to include new elements, contract left to satisfy constraints. Avoid redundant recalculation by updating window state incrementally.

### Two Main Types

#### 1. Fixed-Size Window
Window size is constant (e.g., exactly k elements).
- Slide once across array using two pointers
- Maintain running calculation (sum, hash, frequency)
- Time: O(n) — each element enters and exits window once

Pattern:
```
for (int i = 0; i < n; i++) {
    add nums[i] to window
    if (i >= k) {
        remove nums[i-k] from window
    }
    // Process window of size k
}
```

#### 2. Variable-Size Window
Window expands/contracts based on condition.
- Expand right until condition satisfied or array ends
- Contract left until condition broken or goal achieved
- Time: O(n) — amortized; each pointer moves once

Pattern:
```
int left = 0;
for (int right = 0; right < n; right++) {
    add nums[right] to window
    while (condition_broken) {
        remove nums[left] from window
        left++;
    }
    // Process window, potentially update answer
}
```

### Common Patterns
```
Problem Family                 Window Type   Key Operation
─────────────────────────────────────────────────────────────
Max/Min in window             Fixed         Track max/min value
Longest substring without rep Variable      Char frequency map
Minimum substring (all chars) Variable      Frequency comparison
K distinct characters         Variable      Track distinct count
Subarray sum = target         Variable      Running sum comparison
No more than k occurrences    Variable      Frequency map bound
```

### Complexity Budget
```
n ≤ 100K        → O(n) sliding window is best you can do
Fixed window    → Always O(n) after setup
Variable window → O(n) amortized if window contracts steadily
```

### Data Structures for Sliding Window
```
Use Case                       Structure              Why
────────────────────────────────────────────────────────────
Char/element frequency         unordered_map          Fast lookup, update
Track distinct elements        set or counter         Auto-dedup
Max/Min in window             deque                  O(1) front/back access
All elements in window         vector                 Store for processing
Sorted window (rare)           multiset               Maintain order
```

### Key Properties of Sliding Window
1. **Forward only**: Left and right pointers never move backward
2. **Amortized O(n)**: Each element processed constant times total
3. **No rework**: State updated incrementally, no re-scanning
4. **Constraint-driven**: Window validity tied to problem condition

### Common Mistakes
1. **Wrong update order**: Remove before add (or vice versa) causes off-by-one
2. **Forgetting boundaries**: Checking right bounds or not handling window edges
3. **Wrong data structure**: Using hash set for "all chars" when map needed (need counts!)
4. **Not tracking window size**: Fixed-size window needs length check
5. **Updating answer too late**: Should update before shrinking left
6. **Infinite loops**: Condition never satisfies, left never reaches right
7. **Resetting data structure**: Should update incrementally, not clear and rebuild

### Interview Tips
1. **Ask about duplicates**: Are elements unique? Affects data structure (set vs map)
2. **Clarify target**: Exact match, at most, at least? Determines window contract logic
3. **Two pointer pitfall**: "Sliding window" != "two pointer"; know the difference!
4. **Visualize**: Draw window on example, track left/right pointers explicitly
5. **Test boundaries**: Empty window, window of size 1, entire array as window
6. **Incremental updates**: Prove that state changes correctly per element added/removed
7. **Optimization**: After solving, ask "can we optimize space/time further?" (rarely yes)

### Interview Patterns by Difficulty
**Easy**: Max sum subarray of size k, max of all subarrays of size k  
**Medium**: Longest substring without repeating, minimum window substring, longest substring with k distinct  
**Hard**: Sliding window median, substring with concatenation of words, minimum window with constraints
