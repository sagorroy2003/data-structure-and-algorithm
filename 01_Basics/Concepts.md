# 01_Basics

## Concepts

### What This Module Covers
This module builds the baseline required for all later DSA topics:
- Time and space complexity
- Input constraints and algorithm selection
- Core C++ STL usage
- Edge-case thinking and test discipline

### Complexity Primer
```
Complexity      Typical Meaning
---------------------------------------------
O(1)            Constant-time operation
O(log n)        Halving search space (binary search)
O(n)            Single pass
O(n log n)      Sorting + linear processing
O(n^2)          Nested loops over n
O(2^n)          Exponential recursion/backtracking
```

### Constraint-to-Approach Heuristic
```
n <= 20         Backtracking / bitmask may be feasible
n <= 1e3        O(n^2) often acceptable
n <= 1e5        Prefer O(n log n) or O(n)
n <= 1e6        Aim O(n)
```

### Core STL You Should Know
- `vector`: dynamic array
- `unordered_map`: average O(1) hash map
- `unordered_set`: average O(1) membership
- `set` / `map`: ordered tree O(log n)
- `queue`, `stack`, `deque`
- `priority_queue`: heap
- `<algorithm>`: `sort`, `reverse`, `lower_bound`, `upper_bound`

### Coding Workflow in Interviews
1. Clarify inputs/outputs and constraints
2. State brute force baseline
3. Identify bottleneck
4. Propose optimized approach
5. Code + dry run + edge checks

### Common Beginner Mistakes
1. Ignoring empty input or single-element cases
2. Integer overflow (`int` vs `long long`)
3. Off-by-one in loops and ranges
4. Using wrong data structure for required operation
5. Writing code before proving correctness idea

### Interview Tips
1. Always say complexity out loud
2. Pick names that express intent (`left`, `right`, `freq`)
3. Keep invariants explicit in comments
4. Test with minimal and adversarial cases
5. Prefer clarity over clever tricks unless needed

### Pattern Bridge to Next Topics
- Arrays: indexing, prefix sums, two pointers
- Strings: frequency maps, parsing windows
- Linked lists: pointer safety and edge handling
- Graph/DP later: state and transition discipline starts here
