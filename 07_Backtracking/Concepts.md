# Backtracking

## Definition
Backtracking is an algorithmic technique that explores all possible solutions systematically, abandoning a solution path (backtracking) as soon as it determines that the path cannot lead to a valid solution.

## Key Properties
- Builds solutions incrementally using a recursive structure.
- Prunes branches that violate constraints, avoiding wasteful exploration.
- Uses a state representation that captures partial solutions.
- Must undo changes when backtracking to maintain correctness.
- Particularly effective when the search space is exponential but highly constrained.

## Internal Structure (ASCII Diagram)
Backtracking tree for permutations [1,2,3]:
            []
         /   |   \
       [1]  [2]  [3]
      /  \   / \  / \
    [1,2][1,3][2,1][2,3][3,1][3,2]
    ...

## Time & Space Complexity Table
| Operation                | Best | Average | Worst | Space |
|--------------------------|------|---------|-------|-------|
| Permutations (n items)   | —    | O(n!)   | O(n!) | O(n)  |
| Combinations C(n,k)      | —    | O(C(n,k))| O(2^n) | O(n) |
| Subsets (power set)      | —    | O(2^n)  | O(2^n)| O(n)  |
| N-Queens                 | —    | —       | O(n!) | O(n)  |
| Word search in grid      | —    | —       | O(n!) | O(n)  |

## Complexity Budget (Interview Decision Guide)
| Input Size (n)    | Max Allowed Complexity | Typical Algorithm         |
|------------------|------------------------|---------------------------|
| n ≤ 10           | O(n!)                  | Permutations, all subsets |
| n ≤ 20           | O(2^n)                 | Subsets, bitmask DP       |
| n ≤ 100          | O(n^3)                 | DP, nested recursion      |
| n ≤ 1,000        | O(n^2)                 | Nested loops              |
| n ≤ 100,000      | O(n log n)             | Merge sort, balanced tree |
| n ≤ 1,000,000    | O(n)                   | Linear scan               |
| n ≤ 10^8         | O(log n) or O(1)       | Binary search, math       |

## Common Patterns for This Topic
- Permutations and combinations
- Power set and subsets
- Partitioning problems
- N-ary tree generation
- Word search and pattern matching
- Constraint satisfaction problems
- Graph coloring

## Pattern Trigger Table
| If the problem says...                | Think...                    |
|--------------------------------------|-----------------------------|
| "all permutations"                  | Backtracking with swap      |
| "all subsets"                       | Bit mask or recursive choice|
| "all combinations"                  | Backtracking with index     |
| "partition a string"                | Backtracking with splits    |
| "word search in grid"               | DFS + backtracking          |
| "sudoku or puzzle solving"          | Constraint backtracking     |

## STL Tools for This Topic (C++ Specific)
- vector<vector<int>> result           → store all solutions
- vector<int> currentPath              → track current partial solution
- unordered_set<int> used              → track used elements
- vector<bool> visited                 → mark visited cells in grid
- swap(a, b)                           → in-place permutation building
- push_back / pop_back                 → build/undo partial solutions
- reverse(v.begin(), v.end())          → restore after modifications

## Key Formulas / Math
- Permutations of n: n!
- Combinations C(n, k): n! / (k! * (n-k)!)
- Subsets: 2^n
- Time complexity often: O(branching_factor ^ depth)
- Pruning can reduce practical runtime significantly

## Common Mistakes
- Forgetting to undo state changes when backtracking.
- Generating duplicates in combinations or permutations.
- Not breaking early when all valid solutions are found.
- Using pass-by-value instead of modifying in-place, wasting memory.
- Incorrect loop bounds or termination conditions.
- Not tracking visited/used elements properly.

## Interview Tips
- Draw a small example recursion tree before coding.
- Explain the state representation and what gets undone.
- Identify pruning opportunities that eliminate large branches.
- Mention how duplicate avoidance is handled (sorting, seen sets, etc).
- Discuss time complexity and why it's unavoidably exponential if solved correctly.
