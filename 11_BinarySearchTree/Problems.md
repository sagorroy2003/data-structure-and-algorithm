# 11_BinarySearchTree — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Search in a Binary Search Tree | Easy | LeetCode | BST Search | [LeetCode 700](https://leetcode.com/problems/search-in-a-binary-search-tree/) | 10 min | ☐ |
| 2 | Insert into a Binary Search Tree | Easy | LeetCode | BST Insert | [LeetCode 701](https://leetcode.com/problems/insert-into-a-binary-search-tree/) | 11 min | ☐ |
| 3 | Minimum Absolute Difference in BST | Easy | LeetCode | Inorder Traversal | [LeetCode 530](https://leetcode.com/problems/minimum-absolute-difference-in-bst/) | 12 min | ☐ |
| 4 | Range Sum of BST | Easy | LeetCode | Range DFS | [LeetCode 938](https://leetcode.com/problems/range-sum-of-bst/) | 10 min | ☐ |
| 5 | Convert Sorted Array to BST | Easy | LeetCode | Balanced Building | [LeetCode 108](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/) | 13 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Kth Smallest Element in BST | Medium | LeetCode | Inorder + Count | [LeetCode 230](https://leetcode.com/problems/kth-smallest-element-in-a-bst/) | 20 min | ☐ |
| 2 | Lowest Common Ancestor of BST | Medium | LeetCode | BST Property LCA | [LeetCode 235](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/) | 18 min | ☐ |
| 3 | Delete Node in a BST | Medium | LeetCode | BST Deletion | [LeetCode 450](https://leetcode.com/problems/delete-node-in-a-bst/) | 22 min | ☐ |
| 4 | Inorder Successor in BST | Medium | LeetCode | Successor Pattern | [LeetCode 285](https://leetcode.com/problems/inorder-successor-in-bst/) | 21 min | ☐ |
| 5 | Count of Smaller Elements to the Right | Medium | LeetCode | BST Insert Order | [LeetCode 315](https://leetcode.com/problems/count-of-smaller-elements-to-the-right/) | 24 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Recover Binary Search Tree | Hard | LeetCode | Find Swapped Nodes | [LeetCode 99](https://leetcode.com/problems/recover-binary-search-tree/) | 38 min | ☐ |
| 2 | Closest Binary Search Tree Value II | Hard | LeetCode | K Closest Neighbors | [LeetCode 272](https://leetcode.com/problems/closest-binary-search-tree-value-ii/) | 40 min | ☐ |
| 3 | Split Binary Search Tree | Hard | LeetCode | BST Splitting | [LeetCode 776](https://leetcode.com/problems/split-bst/) | 42 min | ☐ |

---

## Notes
- **Inorder traversal** of BST yields sorted sequence—use for validation and rank queries
- **Successor/predecessor** patterns: rightmost of left subtree (predecessor) or leftmost of right subtree (successor)
- **LCA simplification**: In BST, if p < root < q, root is LCA (no need to search subtrees)
- **Balanced construction**: Build BST from sorted array by choosing middle element as root (ensures O(log n) height)
