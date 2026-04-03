# Linked List

## Definition
A linked list is a linear data structure made of nodes, where each node stores data and a reference to the next node. Unlike arrays, nodes do not need to be stored contiguously in memory.

## Key Properties
- Dynamic size: grows and shrinks easily.
- Sequential access: no constant-time indexing.
- Insertion and deletion are efficient when the node position is known.
- Pointer manipulation is the core skill in linked list problems.
- Common variants include singly linked list, doubly linked list, and circular linked list.

## Internal Structure (ASCII Diagram)
head
 |
 v
[data|next] -> [data|next] -> [data|next] -> NULL

## Time & Space Complexity Table
| Operation        | Best | Average | Worst | Space |
|-----------------|------|---------|-------|-------|
| Access           | O(1) | O(n)    | O(n)  | O(1)  |
| Search           | O(1) | O(n)    | O(n)  | O(1)  |
| Insert at head   | O(1) | O(1)    | O(1)  | O(1)  |
| Insert at tail   | O(1) | O(n)    | O(n)  | O(1)  |
| Insert in middle | O(1) | O(n)    | O(n)  | O(1)  |
| Delete node      | O(1) | O(n)    | O(n)  | O(1)  |

## Complexity Budget (Interview Decision Guide)
| Input Size (n)    | Max Allowed Complexity | Typical Algorithm         |
|------------------|------------------------|---------------------------|
| n ≤ 10           | O(n!)                  | Permutations, brute force |
| n ≤ 20           | O(2^n)                 | Subsets, bitmask DP       |
| n ≤ 100          | O(n^3)                 | Floyd-Warshall, 3-sum     |
| n ≤ 1,000        | O(n^2)                 | Nested pointer scans      |
| n ≤ 100,000      | O(n log n)             | Merge sort, balanced tree |
| n ≤ 1,000,000    | O(n)                   | Single-pass pointer logic |
| n ≤ 10^8         | O(log n) or O(1)       | Binary search, math       |

## Common Patterns for This Topic
- Fast and slow pointers
- Dummy head technique
- Reversal in-place
- Two-pointer merging
- Cycle detection
- Pointer deletion and relinking

## Pattern Trigger Table
| If the problem says...                | Think...                    |
|--------------------------------------|-----------------------------|
| "detect a cycle"                    | Fast/slow pointers          |
| "find middle node"                  | Fast/slow pointers          |
| "merge two sorted lists"            | Two-pointer merge           |
| "reverse the list"                  | In-place pointer reversal   |
| "remove nth node"                   | Dummy head + two pointers   |
| "palindrome linked list"            | Reverse second half         |

## STL Tools for This Topic (C++ Specific)
- struct ListNode { int val; ListNode* next; } → linked list node
- vector<int> vals;                          → helper to build/test lists
- stack<ListNode*> st;                       → reverse traversal aid
- unordered_set<ListNode*> visited;         → cycle detection in brute force
- reverse(...)                               → useful for auxiliary arrays

## Key Formulas / Math
- If fast moves 2 steps and slow moves 1, the relative speed is 1 node per iteration.
- In a cycle, when fast and slow meet, moving one pointer from head and one from the meeting point finds the cycle entry.

## Common Mistakes
- Forgetting to save `next` before rewiring pointers.
- Losing the head of the list during reversal.
- Not handling `nullptr` or single-node lists.
- Skipping the dummy node in deletion problems.
- Creating cycles accidentally while merging or reversing.

## Interview Tips
- Always draw the pointers on paper before coding.
- Say out loud which pointer moves first and why.
- Mention edge cases explicitly: empty list, one node, two nodes, cycle/no cycle.
- For reversal problems, explain the three-pointer pattern before writing code.
