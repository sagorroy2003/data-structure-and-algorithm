# Stack & Queue

## Definition
A stack is a linear data structure that follows Last-In, First-Out (LIFO). A queue is a linear data structure that follows First-In, First-Out (FIFO). Both are used to manage ordered processing with different access rules.

## Key Properties
- Stack operations happen at one end called the top.
- Queue operations insert at the rear and remove from the front.
- Both support efficient amortized push/pop operations.
- They are common in parsing, BFS, monotonic structures, and simulation.
- Deques can act as both stack and queue when needed.

## Internal Structure (ASCII Diagram)
Stack:
top
 v
[5]
[3]
[9]

Queue:
front -> [9] -> [3] -> [5] <- rear

## Time & Space Complexity Table
| Operation        | Best | Average | Worst | Space |
|-----------------|------|---------|-------|-------|
| Push            | O(1) | O(1)    | O(1)  | O(1)  |
| Pop             | O(1) | O(1)    | O(1)  | O(1)  |
| Top / Front     | O(1) | O(1)    | O(1)  | O(1)  |
| Search          | O(1) | O(n)    | O(n)  | O(1)  |
| Enqueue         | O(1) | O(1)    | O(1)  | O(1)  |
| Dequeue         | O(1) | O(1)    | O(1)  | O(1)  |

## Complexity Budget (Interview Decision Guide)
| Input Size (n)    | Max Allowed Complexity | Typical Algorithm         |
|------------------|------------------------|---------------------------|
| n ≤ 10           | O(n!)                  | Permutations, brute force |
| n ≤ 20           | O(2^n)                 | Subsets, bitmask DP       |
| n ≤ 100          | O(n^3)                 | DP, nested scans          |
| n ≤ 1,000        | O(n^2)                 | Naive simulation          |
| n ≤ 100,000      | O(n log n)             | Heap, balanced structures |
| n ≤ 1,000,000    | O(n)                   | Stack/queue scans         |
| n ≤ 10^8         | O(log n) or O(1)       | Math, constant-time ops   |

## Common Patterns for This Topic
- Balanced parentheses / parsing
- Monotonic stack
- BFS level traversal
- Sliding window maximum with deque
- Expression evaluation
- Design problems with min/max tracking

## Pattern Trigger Table
| If the problem says...                | Think...                    |
|--------------------------------------|-----------------------------|
| "valid parentheses"                 | Stack                       |
| "next greater element"              | Monotonic stack             |
| "level order traversal"             | Queue / BFS                 |
| "minimum in constant time"          | Auxiliary stack             |
| "window maximum"                    | Monotonic deque             |
| "reverse polish notation"          | Stack                       |

## STL Tools for This Topic (C++ Specific)
- stack<int> st                     → LIFO structure
- queue<int> q                      → FIFO structure
- deque<int> dq                     → double-ended queue
- priority_queue<int> pq            → heap-based ordered access
- priority_queue<int, vector<int>, greater<int>> minpq → min-heap
- string s                          → parsing expressions
- vector<int> ans                   → result storage

## Key Formulas / Math
- Queue size after k pushes and m pops: size = k - m
- Stack depth represents current nesting or pending work.
- For monotonic stacks, each element is pushed and popped at most once, giving O(n).

## Common Mistakes
- Forgetting to check for empty stack before top/pop.
- Mixing up stack top and queue front semantics.
- Not handling leftover elements after a parsing loop.
- Using a stack when a deque is actually needed for window extrema.
- Off-by-one errors while matching parentheses.

## Interview Tips
- State the invariant: what the stack or queue currently represents.
- Explain why each element is processed once or twice at most.
- For parsing problems, describe token handling before coding.
- For monotonic structures, say what order the stack/deque maintains.
