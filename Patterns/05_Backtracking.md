# Backtracking

## When to Use
- Generate all valid combinations/permutations
- Constraint satisfaction (N-Queens, Sudoku)

## Template
```cpp
void dfs(State& st) {
    if (is_solution(st)) { record(st); return; }
    for (Choice c : candidates(st)) {
        if (!valid(st, c)) continue;
        apply(st, c);
        dfs(st);
        undo(st, c);
    }
}
```

## Pruning Ideas
- Early invalid checks
- Bounding (cannot beat current best)
- Ordering choices to fail fast

## Classic Problems
- Subsets / permutations / combinations
- Word Search
- N-Queens

## Pitfalls
- Forgetting undo step
- Shared mutable state bugs
- Missing visited guard in grid/backtracking
