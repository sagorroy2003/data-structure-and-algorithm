# Dynamic Programming

## When to Use
- Optimal substructure + overlapping subproblems
- Min/max/count ways under transitions

## Workflow
1. Define state
2. Write transition
3. Set base cases
4. Choose top-down or bottom-up

## Common Forms
- 1D DP (Fibonacci, House Robber)
- 2D DP (LCS, Edit Distance)
- Knapsack DP
- Interval DP (Burst Balloons)

## Template
```cpp
for (int i = ... ) {
    for (int j = ... ) {
        dp[i][j] = combine(previous states);
    }
}
```

## Pitfalls
- Incorrect state definition
- Missing base initialization
- Wrong loop order
- Forgetting space optimization opportunity
