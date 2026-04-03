/*
 * PROBLEM   : Maximum Depth of Binary Tree
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/maximum-depth-of-binary-tree/
 * DIFFICULTY: Easy
 * PATTERN   : DFS / Recursion
 * TARGET    : 10 minutes
 *
 * Given the root of a binary tree, return its maximum depth.
 * Maximum depth is the number of nodes along the longest path from root to leaf.
 *
 * Example:    3
 *            / \
 *           9  20
 *             /  \
 *            15   7
 * Output: 3 (path 3 → 20 → 15)
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

/*
 * APPROACH 1: BRUTE FORCE (Bottom-up DFS without memoization)
 * ────────────────────────────────────────────────────────────
 * For each node, recursively find max depth of left and right subtrees.
 * Recalculate same subtrees multiple times if tree has shared structure (in this problem, no sharing).
 * Time: O(n) — visit each node once
 * Space: O(h) — recursion stack depth = tree height
 *
 * This is actually optimal for this problem since each node visited once.
 */

/*
 * APPROACH 2: DFS RECURSION (Optimal Clean Version)
 * ────────────────────────────────
 * Define: maxDepth(node) = 1 + max(maxDepth(left), maxDepth(right))
 * Base case: if node is null, return 0
 *
 * Time: O(n) — visit each node exactly once
 * Space: O(h) — recursion stack, where h = height
 *        Best: O(log n) for balanced tree
 *        Worst: O(n) for skewed tree
 *
 * Why this works:
 * - Leaf nodes return 1 (themselves plus 0 from children)
 * - Internal nodes return 1 + max of children's depths
 * - Recursion naturally computes depths bottom-up
 */

class Solution {
public:
    int maxDepth(TreeNode* root) {
        // Base case: null node has depth 0
        if (!root) return 0;

        // Recursion: depth = 1 + max depth of children
        int leftDepth = maxDepth(root->left);
        int rightDepth = maxDepth(root->right);

        return 1 + max(leftDepth, rightDepth);
    }
};

/*
 * ALTERNATIVE APPROACH 3: BFS LEVEL-ORDER
 * ────────────────────────────────────────
 * Traverse level by level using queue.
 * Maximum depth = number of levels processed.
 *
 * Time: O(n) — visit each node once
 * Space: O(w) — queue size = max width of tree
 *        Worse for wide shallow trees, better for skewed trees
 */

class SolutionBFS {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;

        queue<TreeNode*> q;
        q.push(root);
        int depth = 0;

        while (!q.empty()) {
            int levelSize = q.size();
            depth++;

            // Process all nodes at current level
            for (int i = 0; i < levelSize; i++) {
                TreeNode* node = q.front();
                q.pop();

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }

        return depth;
    }
};

/*
 * TEST CASES
 */
int main() {
    // Test 1: Balanced tree
    //      3
    //     / \
    //    9  20
    //      /  \
    //     15   7
    TreeNode* root1 = new TreeNode(3);
    root1->left = new TreeNode(9);
    root1->right = new TreeNode(20);
    root1->right->left = new TreeNode(15);
    root1->right->right = new TreeNode(7);

    Solution sol;
    cout << "Test 1 (DFS): " << sol.maxDepth(root1) << "\n";  // Expected: 3
    SolutionBFS solBFS;
    cout << "Test 1 (BFS): " << solBFS.maxDepth(root1) << "\n";  // Expected: 3

    // Test 2: Skewed tree (all right children)
    //    1
    //     \
    //      2
    //       \
    //        3
    TreeNode* root2 = new TreeNode(1);
    root2->right = new TreeNode(2);
    root2->right->right = new TreeNode(3);

    cout << "Test 2: " << sol.maxDepth(root2) << "\n";  // Expected: 3

    // Test 3: Single node
    TreeNode* root3 = new TreeNode(1);
    cout << "Test 3: " << sol.maxDepth(root3) << "\n";  // Expected: 1

    // Test 4: Empty tree
    cout << "Test 4: " << sol.maxDepth(nullptr) << "\n";  // Expected: 0

    // Test 5: Left-skewed tree
    //        1
    //       /
    //      2
    //     /
    //    3
    TreeNode* root5 = new TreeNode(1);
    root5->left = new TreeNode(2);
    root5->left->left = new TreeNode(3);

    cout << "Test 5: " << sol.maxDepth(root5) << "\n";  // Expected: 3

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Tree:    3
 *         / \
 *        9  20
 *          /  \
 *         15   7
 *
 * maxDepth(3):
 *   → maxDepth(9):
 *      → maxDepth(null) = 0
 *      → maxDepth(null) = 0
 *      → return 1 + max(0, 0) = 1
 *   → maxDepth(20):
 *      → maxDepth(15):
 *         → maxDepth(null) = 0
 *         → maxDepth(null) = 0
 *         → return 1 + max(0, 0) = 1
 *      → maxDepth(7):
 *         → maxDepth(null) = 0
 *         → maxDepth(null) = 0
 *         → return 1 + max(0, 0) = 1
 *      → return 1 + max(1, 1) = 2
 *   → return 1 + max(1, 2) = 3 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Off-by-one error: Returning max(left, right) instead of 1 + max(...)
 *    → Would give 2 for example above (wrong!)
 * 2. Forgetting null check: If root==nullptr at start → NullPointerException
 * 3. Confusing height vs depth from leaf:
 *    Height of node = max(height of children) + 1 ✓
 *    Depth of node = distance from root
 * 4. Using incorrect base case: Should return 0 for null, not 1
 *
 * Key insight: Maximum depth is elegantly computed by recursion—
 * each recursive call adds 1 (current node) and returns max of children.
 */
