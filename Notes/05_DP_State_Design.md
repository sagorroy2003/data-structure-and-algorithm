# DP State Design

## Step-by-Step
1. State: what subproblem does dp[x] represent?
2. Choice: what options are available from this state?
3. Transition: best/count over previous states
4. Base case: smallest solvable states
5. Order: ensure dependencies already computed

## Typical State Shapes
- dp[i]
- dp[i][j]
- dp[i][k]
- interval dp[l][r]

## Optimization
- Memoization for quick correctness
- Convert to tabulation for control
- Reduce dimensions when only previous row/column needed
