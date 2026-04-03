# 15_Greedy

## Concepts

### Definition
**Greedy Algorithms** make locally optimal choices at each step, hoping to find a global optimum. They don't reconsider previous choices (no backtracking). Greedy works when the problem has the **greedy choice property** and **optimal substructure**.

### When Greedy Works
- **Greedy Choice Property**: A globally optimal solution can be constructed by greedily making locally optimal choices
- **Optimal Substructure**: An optimal solution contains optimal solutions to subproblems
- **No Future Dependencies**: Current choice doesn't need to be revised later

### Key Indicators This Is a Greedy Problem
1. "Maximum / minimum" with a single/obvious locally optimal choice
2. Sorting needed followed by linear scan
3. Exchange argument works (prove swapping adjacent elements doesn't hurt)
4. Counterexample hard to find (might be greedy!) or none exists
5. Interval/task scheduling, activity selection, fractional knapsack

### Common Greedy Patterns
```
Pattern                    Problem Family              Approach
──────────────────────────────────────────────────────────────────────
Activity Selection        Interval scheduling        Sort by end time, greedily pick non-overlapping
Huffman Coding           Optimal prefix codes        Build tree bottom-up, always merge two smallest
Fractional Knapsack      Maximize value by weight    Sort by value/weight ratio, fill greedily
Dijkstra's Algorithm     Shortest paths              Always pick closest unvisited node
Prim's MST               Minimum spanning tree       Always add cheapest edge from tree
Kruskal's MST            Minimum spanning tree       Sort edges, union-find to avoid cycles
Task Scheduling          Minimize lateness/cost      Sort by deadline or cost ratio
Coin Change Greedy       Make change (limited)       Use largest coins first (fails general case!)
```

### Complexity Budget
```
n ≤ 100K       → O(n log n) sorting + O(n) greedy typically needed
Interval-based → Often O(n log n) sort + O(n) processing
No sorting     → O(n) greedy passes usually sufficient
```

### When Greedy Fails
```
Problem                          Counterexample
────────────────────────────────────────────────────────────────────
0/1 Knapsack                     Choose highest value/weight first fails
Minimum coins (arbitrary coins)  Greedy by largest coin fails: [1,4,6] make 12
Longest path in DAG              Greedy longest edge fails
Activity selection (weighted)    Greedy by value fails; needs DP
Steiner tree                      Greedy spanning tree fails
```

### Proving Greedy Correctness
1. **Exchange Argument**: Show swapping a greedy choice with optimal choice doesn't reduce solution quality
2. **Induction**: Prove greedy choice leads to optimal for all problem sizes
3. **Contradictory Assumption**: Assume non-greedy solution is better, derive contradiction
4. **Matroid Structure**: Problem exhibits matroid property (mathematical framework for greedy)

### Common Mistakes
1. **Assuming greedy always works**: Test counterexample before committing (coin change!)
2. **Wrong sort order**: Ascending vs descending, or wrong comparison function
3. **Not handling ties**: Multiple elements with same priority may matter
4. **Forgetting constraints**: Some greedy choices violate problem constraints
5. **Incomplete proof**: "Looks greedy" isn't enough; prove it works
6. **Integer overflow**: Summing values without overflow checks
7. **Off-by-one in intervals**: Overlapping definition (inclusive/exclusive boundaries)

### Interview Tips
1. **Ask if greedy works**: Example: "Can we use largest coins first?" Test.
2. **Sort strategically**: Most greedy needs sorting; get the order right
3. **Exchange argument shines**: Proves correctness elegantly
4. **Think DP vs Greedy**: If problem needs revisiting, likely DP; if local choice locks in, likely greedy
5. **Implement carefully**: Greedy is usually simple code, bugs are subtle (off-by-one, overflow)
6. **Know classic patterns**: Activity selection, Huffman, MST, Dijkstra are canonical
7. **Test edge cases**: Single element, all equal, conflicting constraints
8. **Fallback to DP**: If unsure greedy works, code DP instead (slower but correct)

### Interview Patterns by Difficulty
**Easy**: Activity selection, task scheduling, largest number, minimum number of arrows  
**Medium**: Interval scheduling variants, meeting rooms, reorganize string, candy distribution  
**Hard**: SOS (Schedule with weights), IPO scheduling, trapping rainwater with removal, optimal task assignment
