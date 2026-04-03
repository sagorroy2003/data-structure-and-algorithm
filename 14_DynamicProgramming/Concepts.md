# 14_DynamicProgramming

## Concepts

### Definition
**Dynamic Programming (DP)** is a technique to solve problems by breaking them into overlapping subproblems and storing results to avoid recomputation. DP trades space for time, achieving polynomial solutions where greedy/brute force fail.

### Key Principles
- **Optimal Substructure**: Optimal solution built from optimal solutions to subproblems
- **Overlapping Subproblems**: Same subproblems computed multiple times (memoization avoids this)
- **Recurrence Relation**: Formula connecting problem to subproblems
- **Base Cases**: Smallest problem instances with known solutions

### Two Main Approaches
```
1. Top-Down (Memoization)
   ─────────────────────────
   - Recursive solution with caching
   - natural problem decomposition
   - Space: O(states) for recursion stack + memo table
   - Time: sum of unique subproblems
   Code pattern:
     map<state, result> memo;
     int solve(state) {
         if (memo[state] exists) return memo[state];
         result = compute from subproblems;
         memo[state] = result;
         return result;
     }

2. Bottom-Up (Tabulation)
   ──────────────────────
   - Iterative DP, build table from base cases
   - guaranteed no stack overflow
   - Space: O(states) for DP table
   - Time: iterate all states once
   Code pattern:
     vector<int> dp(n);
     dp[0] = base_case;
     for (int i = 1; i < n; i++) {
         dp[i] = compute from dp[i-1], dp[i-2], etc.
     }
     return dp[n-1];
```

### Complexity Budget
```
n ≤ 20         → O(2^n) bitmask DP acceptable
n ≤ 500        → O(n²) or O(n² log n) DP acceptable
n ≤ 5000       → O(n²) DP required
n ≤ 100K       → O(n) or O(n log n) only
m, n ≤ 1000    → O(m*n) 2D DP acceptable
m, n ≤ 100K    → O(m*n) infeasible, need smarter approach
```

### Common DP Patterns
```
Pattern                Examples                          Approach
─────────────────────────────────────────────────────────────────────
Linear DP              Fibonacci, climbing stairs, coins  dp[i] depends on dp[i-1], dp[i-2]
2D DP / Grid           Min path sum, unique paths        dp[i][j] depends on dp[i-1][j], dp[i][j-1]
Knapsack               0/1 knapsack, partition subset    dp[i][w] tracks max value with weight w
String DP              Edit distance, LCS, regex match   dp[i][j] on substring/superstring
Interval DP            Burst balloons, matrix chain      dp[i][j] on subarray [i,j]
Tree DP                Tree DP for houses/robbers        dp[node][state] on subtree
Bitmask DP             TSP, subset enumeration           dp[mask][i] on subset mask, end at i
Digit DP               Counting numbers with properties  dp[pos][tight][...] building digits
```

### Optimization Techniques
```
Technique              Reduces From   To        When Applicable
─────────────────────────────────────────────────────────────────
Space Optimization    O(n²) → O(n)   Rolling array  Only need prev row/col
Monotonic Queue       O(n²) → O(n)   Deque sliding  Min/max of sliding window in DP
Convex Hull Trick     O(n²) → O(n)   CHT/Slope trick  Linear recurrence optimization
Segment Tree / BIT    O(n²) → O(n log n)  Range queries in DP
Matrix Exponentiation O(n) → O(log n)  Matrix power   Linear recurrence relations
```

### Common Mistakes
1. **Wrong base case**: Off-by-one or missing boundary conditions
2. **Inefficient recurrence**: Top-down without memoization = exponential time
3. **State representation**: Choosing state that doesn't uniquely identify subproblem
4. **Array bounds**: Accessing dp[i-2] when i < 2 without check
5. **Unnecessary states**: Including irrelevant info, bloating state space
6. **Forgetting transitions**: Missing paths in recurrence relation
7. **Integer overflow**: Summing many values without using long long
8. **Not space-optimizing**: Using O(n²) when O(n) possible

### Interview Tips
1. **Recognize DP problems**: Look for "maximum/minimum", "count ways", "can we achieve"
2. **Define state clearly**: Write down what dp[i] or dp[i][j] means before coding
3. **Write recurrence first**: Derive formula on paper before implementation
4. **Test base cases**: Ensure dp[0], dp[1] are correct before full solution
5. **Consider optimizations**: Can space be reduced? Can transitions be sped up?
6. **Memoization vs Tabulation**: Memoization easier for complex dependencies
7. **State compression**: Bitmask DP for small n (≤ 20)
8. **Practice transitions**: Many problems differ only in transition logic

### Interview Patterns by Difficulty
**Easy**: Fibonacci, climbing stairs, max subarray (Kadane), best time to buy stock  
**Medium**: 0/1 knapsack, coin change, LCS, edit distance, unique paths, partition subset  
**Hard**: Wildcard matching, longest increasing subsequence variants, optimal game play, min cost tile painting
