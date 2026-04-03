# Recursion & Backtracking

## Definition
Recursion is a programming technique where a function calls itself to solve smaller instances of the same problem. Backtracking is a specialized use of recursion that explores all possible solutions by undoing choices.

## Key Properties
- Every recursive function needs a base case to terminate.
- The recurrence relation defines how a problem breaks into smaller subproblems.
- Memoization stores results of subproblems to avoid recomputation.
- Backtracking explores the solution space by building and undoing partial solutions.
- Stack depth must be reasonable to avoid stack overflow.

## Internal Structure (ASCII Diagram)
Recursion tree for Fibonacci(4):
                F(4)
               /    \
            F(3)     F(2)
           /   \      /   \
        F(2)   F(1) F(1)  F(0)
       /  \
    F(1)  F(0)

## Time & Space Complexity Table
| Operation                | Best | Average | Worst | Space |
|--------------------------|------|---------|-------|-------|
| Fibonacci (naive)        | —    | O(2^n)  | O(2^n)| O(n)  |
| Fibonacci (memoized)     | —    | O(n)    | O(n)  | O(n)  |
| Backtracking (N-Queens)  | —    | —       | O(n!) | O(n)  |
| DFS on tree              | —    | O(n)    | O(n)  | O(n)  |
| Permutations             | —    | —       | O(n!) | O(n)  |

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
- Base case + recursive relation
- Divide and conquer
- Memoization / top-down DP
- Backtracking with pruning
- Permutations and combinations
- Tree and graph traversal
- Subsets and power set generation

## Pattern Trigger Table
| If the problem says...                | Think...                    |
|--------------------------------------|-----------------------------|
| "all possible combinations"         | Backtracking               |
| "all permutations"                  | Backtracking with swap     |
| "solve by breaking into subproblems"| Divide and conquer          |
| "memoization or caching"            | Top-down DP                |
| "word break" or "word ladder"       | DFS with memoization       |
| "tree traversal"                    | Recursion on left/right    |

## STL Tools for This Topic (C++ Specific)
- vector<vector<int>> result           → store all solutions
- vector<int> currentPath              → track current solution
- unordered_map<int, int> memo         → memoization cache
- vector<bool> used                    → track used elements in backtracking
- set<vector<int>> seen                → deduplicate solutions
- push_back / pop_back                 → build/undo partial solutions

## Key Formulas / Math
- nth Fibonacci: F(n) = F(n-1) + F(n-2), F(0)=0, F(1)=1
- Permutations of n items: n!
- Combinations C(n, k): n! / (k! * (n-k)!)
- Time for backtracking: often O(branching_factor ^ depth)

## Common Mistakes
- Forgetting the base case, leading to infinite recursion.
- Modifying global state without reverting it, causing wrong answers.
- Using pass-by-value in deep recursion, wasting stack space.
- Not pruning search space in backtracking, making it exponential.
- Stack overflow from unbalanced recursion (always on one side).
- Off-by-one errors in recursive indices.

## Interview Tips
- Draw the recursion tree before coding to understand the structure.
- Identify the base case first and state it out loud.
- Explain how the recursive relation reduces the problem.
- For backtracking, explain what the partial solution represents and when to undo.
- Mention memoization if the subproblems repeat.
