# Binary Search

## Definition
Binary search is an efficient algorithm for finding a target value in a sorted array by repeatedly dividing the search space in half, eliminating half the remaining elements with each comparison.

## Key Properties
- Requires a sorted or partially sorted array to function correctly.
- Divides the search space by half in each iteration.
- Particularly effective for searching, finding boundaries, and answering range queries.
- Can be applied to problems beyond simple searches (e.g., binary search on answer).
- Works on both arrays and abstract search spaces defined by a predicate.

## Internal Structure (ASCII Diagram)
Search for 7 in sorted array:
Array: [1, 3, 5, 7, 9, 11, 13]
Index:  0  1  2  3  4   5   6

Step 1: left=0, right=6, mid=3, array[3]=7
        Found! Return 3

## Time & Space Complexity Table
| Operation              | Best | Average | Worst | Space |
|------------------------|------|---------|-------|-------|
| Standard binary search | O(1) | O(log n)| O(log n) | O(1) |
| Recursive binary search| O(1) | O(log n)| O(log n) | O(log n) |
| Search in rotated     | —    | O(log n)| O(log n) | O(1) |
| Median of arrays      | —    | O(log(min(m,n))) | — | O(1) |

## Complexity Budget (Interview Decision Guide)
| Input Size (n)    | Max Allowed Complexity | Typical Algorithm         |
|------------------|------------------------|---------------------------|
| n ≤ 10           | O(n!)                  | Permutations, brute force |
| n ≤ 20           | O(2^n)                 | Subsets, bitmask DP       |
| n ≤ 100          | O(n^3)                 | DP, nested scans          |
| n ≤ 1,000        | O(n^2)                 | Nested loops              |
| n ≤ 100,000      | O(n log n)             | Merge sort, segment tree  |
| n ≤ 1,000,000    | O(n)                   | Two pointers, linear scan |
| n ≤ 10^8         | O(log n) or O(1)       | Binary search, math       |

## Common Patterns for This Topic
- Standard binary search on sorted array
- Binary search on answer (predicates)
- Search in rotated sorted array
- Search in 2D matrix
- Finding boundaries (first/last occurrence)
- Median of sorted arrays
- Capacity or time allocation problems

## Pattern Trigger Table
| If the problem says...                | Think...                    |
|--------------------------------------|-----------------------------|
| "sorted array"                      | Binary search               |
| "minimize/maximize with constraint" | Binary search on answer     |
| "rotated sorted array"              | Modified binary search      |
| "search in 2D"                      | Binary search per row/col   |
| "first/last occurrence"             | Binary search with boundary |
| "median of sorted data"             | Binary search logic         |

## STL Tools for This Topic (C++ Specific)
- binary_search(v.begin(), v.end(), x)     → true/false, O(log n)
- lower_bound(v.begin(), v.end(), x)       → first >= x
- upper_bound(v.begin(), v.end(), x)       → first > x
- equal_range(v.begin(), v.end(), x)       → pair<lower, upper>
- vector<int> v                            → working with sorted arrays
- sort(v.begin(), v.end())                 → pre-process if needed

## Key Formulas / Math
- Mid calculation: mid = left + (right - left) / 2 to avoid overflow
- Loop condition: while (left < right) or while (left <= right) depending on variant
- Post-loop analysis: left will be at the first element >= target for lower_bound logic
- Search space: halved in each iteration, log n total iterations

## Common Mistakes
- Integer overflow in mid calculation: use left + (right - left) / 2
- Off-by-one errors in loop termination and boundary updates
- Forgetting to check if array is actually sorted before applying binary search
- Not handling edge cases: empty array, single element, target not in array
- Confusing left <= right vs left < right termination conditions
- Not understanding what left/right point to after loop ends

## Interview Tips
- Always verify the array is sorted or partially sorted before applying.
- Explain the invariant: what properties left and right maintain at each step.
- When searching for a range, discuss lower_bound and upper_bound separately.
- For "search on answer" problems, clearly define the predicate first.
- Mention time complexity and why it beats linear scan.
