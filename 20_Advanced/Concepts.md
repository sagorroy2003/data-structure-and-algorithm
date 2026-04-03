# 20_Advanced

## Concepts

### Definition
**Advanced DSA** combines multiple foundational patterns in one problem. Interview-hard questions often require:
- Choosing the right abstraction quickly
- Combining two or more techniques
- Proving correctness and discussing tradeoffs

### What "Advanced" Usually Means
1. Multi-pattern fusion (graph + heap, trie + DFS, DP + binary search)
2. Strict complexity constraints
3. Edge-case-heavy implementation
4. Design-style APIs with invariants
5. Hard-to-spot reduction to known templates

### Meta Patterns You Must Recognize
```
Pattern Fusion                         Typical Problem Type
--------------------------------------------------------------------------
Binary Search on Answer + Greedy       Min/max feasible threshold problems
Graph + Topological Sort               Ordering with constraints
Graph + Dijkstra/0-1 BFS               Weighted shortest path variants
DP + Monotonic Queue                   Window-optimized transitions
Union-Find + Sorting                   Offline connectivity / MST family
Trie + Backtracking                    Word/grid search families
Heap + Greedy + Sorting                Resource allocation / scheduling
Prefix Sum + Hash                      Subarray constraints and counting
Bitmask DP                             Small n subset optimization
Segment Tree / Fenwick                 Dynamic range query + updates
```

### Complexity Budget (Interview Reality)
```
n <= 2e5         Aim O(n log n) or better
n <= 1e5, q <=1e5  Use segment tree/fenwick, O((n+q) log n)
n <= 20          Bitmask DP O(n * 2^n)
Matrix/grid      Often O(m*n) or O(m*n log(m*n))
```

### Design & Correctness Framework
Before coding, explicitly define:
1. **State**: what each variable/data structure represents
2. **Invariant**: what remains true every iteration
3. **Transition**: how one step updates state
4. **Termination**: why algorithm finishes
5. **Correctness sketch**: exchange argument / induction / contradiction

### Common Advanced Building Blocks
```
Building Block             Why It Appears Often
---------------------------------------------------------------
Priority Queue             Dynamic best-choice retrieval
Deque                      Monotonic optimization in O(n)
Disjoint Set Union         Fast union/find over components
Ordered Map / Set          Maintain sorted dynamic data
Topological Sort           Dependency resolution
Memoization / Tabulation   Exponential-to-polynomial reduction
Binary Indexed Tree        Prefix query + point update
Segment Tree               Range query + range/point update
```

### Hard Problem Debug Checklist
1. Verify indexing convention (0-based vs 1-based)
2. Check integer overflow (`long long`)
3. Validate boundary conditions (empty/single/full)
4. Confirm monotonic assumptions before binary search
5. Ensure graph direction is correct
6. Avoid duplicate counting in DFS/BFS traversals
7. Confirm data structure invariants after every update

### Interview Communication Tips
1. Start with brute-force baseline and bottleneck
2. State target complexity before coding
3. Explain why chosen structure is necessary
4. Narrate invariants while coding
5. Add 2-3 adversarial test cases
6. Mention tradeoffs (time vs memory vs implementation risk)

### Common Mistakes
1. Overengineering when simpler pattern works
2. Mixing incompatible invariants from two techniques
3. Ignoring corner constraints in API design problems
4. Not proving binary-search predicate monotonicity
5. Using recursion where stack depth can overflow

### Interview Patterns by Difficulty
**Easy**: Data structure design lite, straightforward simulation with map/set  
**Medium**: Combined greedy + heap, graph ordering, custom comparator pipelines  
**Hard**: Multi-structure orchestration (graph + DP + heap), state compression, offline queries
