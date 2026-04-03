# 11_BinarySearchTree

## Concepts

### Definition
**Binary Search Tree (BST)** is a sorted binary tree where each node's left subtree contains only values < node value, and right subtree contains only values > node value. This ordering property enables efficient searching, insertion, and deletion operations.

### Key Properties
- **Ordering**: left < root < right at every node (recursively)
- **Search**: O(log n) average, O(n) worst case (skewed tree)
- **Insertion**: Find correct position maintaining BST property, then link
- **Deletion**: Three cases—leaf (remove), one child (bypass), two children (use inorder successor/predecessor)
- **In-order Traversal**: Yields sorted sequence (defines BST correctness)
- **Balanced BST**: Height O(log n) (AVL trees, Red-Black trees); unbalanced can degenerate to linked list

### Balancing Strategies
```
Self-balancing BSTs maintain height ≈ log n:
- AVL Tree: Heights of left & right subtrees differ by at most 1
  Rotations: Single (LL, RR) or Double (LR, RL)
  Time: O(log n) insert/delete/search
  Space: O(1) extra per node (height metadata)

- Red-Black Tree: 5 properties including color invariant
  Simpler rebalancing than AVL (fewer rotations)
  Time: O(log n) guaranteed
  Used by: TreeMap/TreeSet in Java, std::map in C++

- Splay Tree: Last accessed node moves to root via splaying
  Time: Amortized O(log n)

For this problem set: Focus on BST fundamentals + basic balancing logic.
```

### Operation Complexity Matrix
```
╔═════════════╦════════════╦════════════╦════════════╦═══════════════╗
║ Operation   ║ Best       ║ Average    ║ Worst      ║ Balanced (AVL)║
╠═════════════╬════════════╬════════════╬════════════╬═══════════════╣
║ Search      ║ O(1) root  ║ O(log n)   ║ O(n)       ║ O(log n)      ║
║ Insert      ║ O(1) root  ║ O(log n)   ║ O(n)       ║ O(log n)      ║
║ Delete      ║ O(1) leaf  ║ O(log n)   ║ O(n)       ║ O(log n)      ║
║ Min/Max     ║ O(h)       ║ O(log n)   ║ O(n)       ║ O(log n)      ║
║ Inorder     ║ O(n)       ║ O(n)       ║ O(n)       ║ O(n)          ║
║ Height Recal║ O(n)       ║ O(n)       ║ O(n)       ║ O(1) per node ║
╚═════════════╩════════════╩════════════╩════════════╩═══════════════╝
h = height
```

### Common Patterns
1. **BST Validation**: Range-based checks ensuring left < root < right recursively
2. **In-order Successor/Predecessor**: Rightmost of left subtree or leftmost of right subtree
3. **Two-pointer on BST**: Use iterators or stacks for simultaneous inorder traversal
4. **Lowest Common Ancestor (LCA)**: Find first node where p and q split (one in left, one in right)
5. **Recovery from Corrupt BST**: Find two swapped nodes via inorder traversal
6. **Augmented BST**: Store sizes at nodes for rank queries (kth smallest)

### STL and BST Implementation
```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// std::map uses BST (Red-Black tree) internally
std::map<int, string> m;          // Sorted by key, O(log n) operations
m[3] = "three";
auto it = m.lower_bound(5);       // First key >= 5
auto it2 = m.upper_bound(5);      // First key > 5

// Manual BST operations
TreeNode* search(TreeNode* root, int val) {
    if (!root || root->val == val) return root;
    if (val < root->val) return search(root->left, val);
    return search(root->right, val);
}

TreeNode* insert(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) root->left = insert(root->left, val);
    else root->right = insert(root->right, val);
    return root;
}
```

### Common Mistakes
1. **Assuming BST remains valid after modifications**: After insert/delete, verify ordering
2. **Forgetting inorder successor/predecessor logic**: For deletion with two children
3. **Using simple comparison**: Check full subtree, not just immediate children
4. **Integer overflow in min/max tracking**: Use LLONG_MIN/LLONG_MAX for INT_MIN/INT_MAX edge cases
5. **Not rebalancing**: Unbalanced BST degenerates to O(n) operations
6. **Modifying tree while traversing**: Create new tree or use flags for deletion marking
7. **Off-by-one in range updates**: After rotation or deletion, parent pointers may be stale

### Interview Tips
1. **Recognize BST structure**: Many problems exploit ordering for efficiency
2. **Inorder traversal finds sorted order**: Use for validation or rank-based queries
3. **Successor/predecessor patterns**: Essential for deletion and range queries
4. **LCA in BST simplifies**: Compare values; doesn't need to search recursively like in general trees
5. **Augmented BST**: If problem asks for kth element, consider storing subtree sizes
6. **Iterator-based traversal**: std::map iterators work like inorder traversal
7. **Test edge cases**: Single node, all same values (violates BST if equality allowed)
8. **Design for balance**: If building BST from sorted array, consider building balanced tree

### Interview Patterns by Difficulty
**Easy**: BST validation, search, insertion, findMin/Max, inorder traversal  
**Medium**: Kth Smallest/Largest, LCA in BST, successor/predecessor, count range  
**Hard**: Recover corrupted BST, serialize/deserialize, count smaller elements, recover from swapped nodes
