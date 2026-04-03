# 10_Trees — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Maximum Depth of Binary Tree | Easy | LeetCode | DFS / Recursion | [LeetCode 104](https://leetcode.com/problems/maximum-depth-of-binary-tree/) | 10 min | ☐ |
| 2 | Invert Binary Tree | Easy | LeetCode | Tree Swap | [LeetCode 226](https://leetcode.com/problems/invert-binary-tree/) | 11 min | ☐ |
| 3 | Path Sum | Easy | LeetCode | DFS + Tracking | [LeetCode 112](https://leetcode.com/problems/path-sum/) | 13 min | ☐ |
| 4 | Balanced Binary Tree | Easy | LeetCode | Height Check | [LeetCode 110](https://leetcode.com/problems/balanced-binary-tree/) | 14 min | ☐ |
| 5 | Same Tree | Easy | LeetCode | Tree Comparison | [LeetCode 100](https://leetcode.com/problems/same-tree/) | 10 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Binary Tree Level Order Traversal | Medium | LeetCode | BFS / Queue | [LeetCode 102](https://leetcode.com/problems/binary-tree-level-order-traversal/) | 20 min | ☐ |
| 2 | Validate Binary Search Tree | Medium | LeetCode | BST Validation | [LeetCode 98](https://leetcode.com/problems/validate-binary-search-tree/) | 21 min | ☐ |
| 3 | Lowest Common Ancestor | Medium | LeetCode | LCA Pattern | [LeetCode 236](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/) | 23 min | ☐ |
| 4 | Binary Tree Zigzag Level Order | Medium | LeetCode | Level Order + Deque | [LeetCode 103](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/) | 24 min | ☐ |
| 5 | Construct Binary Tree from Preorder/Inorder | Medium | LeetCode | Tree Reconstruction | [LeetCode 105](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/) | 25 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Binary Tree Maximum Path Sum | Hard | LeetCode | DFS + Aggregation | [LeetCode 124](https://leetcode.com/problems/binary-tree-maximum-path-sum/) | 38 min | ☐ |
| 2 | Serialize and Deserialize Binary Tree | Hard | LeetCode | Preorder + Reconstruction | [LeetCode 297](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/) | 40 min | ☐ |
| 3 | Valid Sequence from Root to Leaves Word | Hard | LeetCode | DFS w/ Word Matching | [LeetCode 1430](https://leetcode.com/problems/check-if-a-number-is-majority-element-in-a-sorted-array/) | 42 min | ☐ |

---

## Notes
- **Traversal mastery**: Pre/in/post/level traversals are building blocks for most tree problems
- **DFS vs BFS**: DFS (stack/recursion) for path problems; BFS (queue) for level-based problems
- **BST property**: Always validate left < root < right; inorder traversal gives sorted sequence
- **Lowest Common Ancestor (LCA)**: Return node that appears in both left and right subtrees; node itself if one path passes through it
