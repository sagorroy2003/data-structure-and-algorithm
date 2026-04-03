# 10_Trees

## Concepts

### Definition
**Trees** are hierarchical data structures consisting of nodes connected by edges. Each node has at most one parent (except the root). Trees are fundamental for representing hierarchical data, enabling efficient searching/insertion, and modeling real-world structures (file systems, organizational charts, expression trees).

### Key Properties
- **Root**: Node with no parent
- **Leaf**: Node with no children
- **Height**: Longest path from node to leaf; height of tree = height of root
- **Depth**: Distance from root to node
- **Balanced Tree**: Heights of left and right subtrees differ by at most 1 (AVL) or 2 (Red-Black)
- **Perfect Binary Tree**: All internal nodes have two children; all leaves at same level
- **Complete Binary Tree**: All levels filled except possibly last; last level filled left-to-right
- **Full Binary Tree**: Every node has 0 or 2 children

### Tree Traversal Methods
```
DFS (Depth-First Search):
  1. Preorder (Root → Left → Right): Process node before children
     Use: Building tree copy, creating expression evaluation order
  2. Inorder (Left → Root → Right): Process left subtree, then node, then right
     Use: BST in-order traversal yields sorted sequence
  3. Postorder (Left → Right → Root): Process children before node
     Use: Deleting tree, calculating heights/sizes

BFS (Breadth-First Search):
  1. Level-order traversal: Process all nodes at level k before level k+1
     Use: Zigzag traversal, connecting sibling pointers
```

### Complexity Budget
```
n ≤ 100      → O(n²) dynamic programming acceptable
n ≤ 1K       → O(n log n) tree operations required
n ≤ 10K      → O(n) single traversal required
Tree height  → O(h) for balanced trees = O(log n); for skewed trees = O(n)
```

### Traversal Complexity Matrix
```
╔═══════════════╦═════════╦═════════╦═══════════╗
║ Traversal     ║ Time    ║ Space   ║ Use Case  ║
╠═══════════════╬═════════╬═════════╬═══════════╣
║ Preorder DFS  ║ O(n)    ║ O(h)    ║ Tree copy, eval ║
║ Inorder DFS   ║ O(n)    ║ O(h)    ║ BST sorted, validate ║
║ Postorder DFS ║ O(n)    ║ O(h)    ║ Delete, heights ║
║ Level-order   ║ O(n)    ║ O(w)    ║ BFS, connect siblings ║
║ Morris        ║ O(n)    ║ O(1)    ║ Space-optimized ║
╚═══════════════╩═════════╩═════════╩═══════════╝
w = max width (nodes at any level)
h = height
```

### Common Patterns
1. **DFS with Recursion**: Pre/in/postorder via recursive calls
2. **DFS with Stack**: Iterative pre/in/postorder using explicit stacks
3. **BFS with Queue**: Level-order traversal
4. **Pointer Manipulation**: Connect siblings, reverse tree connections
5. **Path Tracking**: Store path during traversal, backtrack on return
6. **Divide & Conquer**: Solve left/right subtrees independently, combine results
7. **Bottom-up DP**: Compute values at leaves, aggregate upward
8. **Top-down with Memoization**: Cache results for subtrees to avoid recomputation

### STL and Tree Implementation
```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// DFS Recursive
void dfs(TreeNode* root) {
    if (!root) return;
    process(root);                 // Preorder
    dfs(root->left);
    dfs(root->right);
}

// BFS Iterative with Queue
void bfs(TreeNode* root) {
    if (!root) return;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();
        process(node);
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
    }
}
```

### Common Mistakes
1. **Not tracking null pointers**: Check `if (!root) return` before accessing children
2. **Off-by-one in height/depth**: Height of null is -1; height of single node is 0
3. **Forgetting to return values**: DFS returns are crucial for bottom-up algorithms
4. **Infinite loops in iterative traversal**: Must pop from queue/stack after processing
5. **Modifying tree during traversal**: Use separate variables for tracking, not modifying pointers mid-recursion
6. **Assuming tree is balanced**: Worst case is skewed tree, O(n) height
7. **Not handling edge cases**: Empty tree, single node, all same values

### Interview Tips
1. **Choose traversal wisely**: Preorder for copying, inorder for BST validation, postorder for aggregation
2. **Recursion vs iteration**: Recursion is cleaner for DFS; iteration (stack) controls flow for special cases
3. **Bottom-up thinking**: Many tree problems solve naturally by combining left/right subtree results
4. **Serialization patterns**: Use preorder + null markers for complete tree recovery
5. **Path/Distance patterns**: Track ancestors in recursion, use LCA (Lowest Common Ancestor) patterns
6. **Know BST properties**: Inorder traversal is sorted; left < root < right
7. **Test on skewed trees**: Many O(h) solutions become O(n²) on linear trees
8. **Use null sentinels**: dummy nodes simplify pointer manipulation in trees

### Interview Patterns by Difficulty
**Easy**: Traversals (pre/in/post/level), max depth, path sum, invert tree  
**Medium**: LCA, validate BST, serialize/deserialize, right view, path with sum  
**Hard**: Binary tree maximum path sum, recover BST, word ladder in tree, closest leaf distance
