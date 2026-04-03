# Two Pointers

## When to Use
- Sorted arrays with pair/triplet constraints
- In-place array transforms (remove duplicates, partition)
- Symmetric checks (palindrome)

## Core Template
```cpp
int left = 0, right = n - 1;
while (left < right) {
    // evaluate
    if (need_larger_value) left++;
    else right--;
}
```

## Movement Rules
- Sorted pair sum:
- If sum < target, move left
- If sum > target, move right
- If sum == target, record answer and move accordingly

## Classic Problems
- Two Sum II
- Container With Most Water
- 3Sum (sort + fixed index + two pointers)
- Trapping Rain Water

## Pitfalls
- Moving wrong pointer after compare
- Ignoring duplicate skipping in 3Sum/4Sum
- Off-by-one in loop conditions
