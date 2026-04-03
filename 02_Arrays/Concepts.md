# Arrays

## Definition
An array is a contiguous sequence of elements stored in memory under one name. Each element is accessed by its index in constant time.

## Key Properties
- Elements are stored contiguously in memory.
- Indexing starts at 0 in C++.
- Random access is $O(1)$.
- Insertions and deletions in the middle usually require shifting.
- Best when the size is known or changes are infrequent.

## Internal Structure (ASCII Diagram)
Index:  [0]   [1]   [2]   [3]   [4]
Value:  [12]  [5]   [8]   [3]   [9]
         |-------------------------|
         contiguous memory block

## Time & Space Complexity Table
| Operation        | Best | Average | Worst | Space |
|-----------------|------|---------|-------|-------|
| Access           | O(1) | O(1)    | O(1)  | O(1)  |
| Search           | O(1) | O(n)    | O(n)  | O(1)  |
| Insert (end)     | O(1) | O(1)    | O(n)  | O(1)  |
| Insert (middle)  | O(n) | O(n)    | O(n)  | O(1)  |
| Delete           | O(n) | O(n)    | O(n)  | O(1)  |

## Complexity Budget (Interview Decision Guide)
| Input Size (n)    | Max Allowed Complexity | Typical Algorithm         |
|------------------|------------------------|---------------------------|
| n ≤ 10           | O(n!)                  | Permutations, brute force |
| n ≤ 20           | O(2^n)                 | Subsets, bitmask DP       |
| n ≤ 100          | O(n^3)                 | Floyd-Warshall, 3-sum     |
| n ≤ 1,000        | O(n^2)                 | Bubble/insertion sort     |
| n ≤ 100,000      | O(n log n)             | Merge sort, BST           |
| n ≤ 1,000,000    | O(n)                   | Two pointers, sliding window |
| n ≤ 10^8         | O(log n) or O(1)       | Binary search, math       |

## Common Patterns for This Topic
- Two pointers
- Sliding window
- Prefix sum
- Hash map / hash set
- Kadane's algorithm
- Sorting + scanning
- Monotonic stack
- Cyclic sort / index mapping

## Pattern Trigger Table
| If the problem says...                | Think...                    |
|--------------------------------------|-----------------------------|
| "subarray with max sum"             | Sliding window / Kadane's   |
| "find pair with target sum"         | Two pointers / HashMap      |
| "sorted + find element"             | Binary search               |
| "remove duplicates in-place"        | Two pointers                |
| "product except self"               | Prefix and suffix products  |
| "water trapped between bars"        | Monotonic stack / two pointers |

## STL Tools for This Topic (C++ Specific)
- vector<int> v(n, 0)             → array of n zeros
- sort(v.begin(), v.end())        → O(n log n) sort
- reverse(v.begin(), v.end())     → reverse a range
- accumulate(v.begin(), v.end(), 0LL) → sum in long long
- *max_element(v.begin(), v.end()) → maximum element
- unordered_map<int, int> mp      → average O(1) lookup
- unordered_set<int> s            → average O(1) membership test

## Key Formulas / Math
- Prefix sum: prefix[i + 1] = prefix[i] + a[i]
- Range sum: sum(l..r) = prefix[r + 1] - prefix[l]
- Kadane's recurrence: bestEndingHere = max(a[i], bestEndingHere + a[i])
- Product except self: leftProduct[i] * rightProduct[i]

## Common Mistakes
- Off-by-one errors during index shifts.
- Forgetting to handle empty arrays or single-element arrays.
- Using int where long long is needed for sums.
- Mutating a vector while still reading from it incorrectly.
- Assuming input is sorted when it is not.

## Interview Tips
- Say out loud whether the array is sorted, mutable, or contains duplicates.
- Clarify whether the solution must be in-place or can use extra space.
- Look for a one-pass or two-pass invariant before brute forcing.
- Mention the tradeoff between contiguous access and costly middle insertions.
