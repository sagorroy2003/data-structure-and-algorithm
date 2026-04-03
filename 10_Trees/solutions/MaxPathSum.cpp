/*
 * PROBLEM   : Binary Tree Maximum Path Sum
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/binary-tree-maximum-path-sum/
 * DIFFICULTY: Hard
 * PATTERN   : DFS + Post-order Aggregation
 * TARGET    : 38 minutes
 *
 * A path in a binary tree is a sequence of nodes where each adjacent pair is connected by an edge.
 * A node can appear in the sequence at most once. The path does not necessarily pass through root.
 * Path sum = sum of all nodes in the path.
 * Return the maximum path sum of any path.
 *
 * Example:    1
 *            / \
 *           2   3
 * Output: 6 (path: 2→1→3)
 *
 * Example:   -10
 *            /  \
 *           9   20
 *              /  \
 *             15   7
 * Output: 42 (path: 15→20→7)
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
 * APPROACH 1: BRUTE FORCE (Exponential)
 * ──────────────────────────────────────
 * For each node, consider all paths:
 * - Path going down left subtree ending at node
 * - Path going down right subtree ending at node
 * - Path combining left + node + right
 * - Paths within left subtree
 * - Paths within right subtree
 * Recalculate overlapping subproblems.
 * Time: O(n²) or worse
 * Space: O(h) recursion
 */

/*
 * APPROACH 2: DFS WITH AGGREGATION (Optimal)
 * ──────────────────────────────────────────
 * Key insight: For each node, track:
 * 1. Maximum path sum THROUGH this node (might include left + node + right)
 * 2. Maximum path sum going DOWN from this node (used by parent)
 *
 * Define: maxGainFromNode(node) = node.val + max(0, maxGainFromNode(left), maxGainFromNode(right))
 * This returns the maximum path sum starting at node going into one of its subtrees.
 * (If both subtrees are negative, don't include them, just return node.val)
 *
 * For each node: maxPathSum = node.val + max(0, gainLeft) + max(0, gainRight)
 * (This is the path through the node combining both subtrees if beneficial)
 *
 * Time: O(n) — visit each node once
 * Space: O(h) — recursion stack
 */

class Solution {
private:
    int maxSum = INT_MIN;

    // Returns max gain from this node going downward
    // (node.val + some path into subtree)
    int maxGain(TreeNode* node) {
        if (!node) return 0;

        int leftGain = max(0, maxGain(node->left));    // Don't include if negative
        int rightGain = max(0, maxGain(node->right));  // Don't include if negative

        // Maximum path sum through this node (combining left + right + node)
        int pathSum = node->val + leftGain + rightGain;
        maxSum = max(maxSum, pathSum);

        // Return maximum gain if parent uses this node
        // (can only go to one subtree, so take max of left or right)
        return node->val + max(leftGain, rightGain);
    }

public:
    int maxPathSum(TreeNode* root) {
        maxGain(root);
        return maxSum;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Balanced tree with positive values
    //      1
    //     / \
    //    2   3
    TreeNode* root1 = new TreeNode(1);
    root1->left = new TreeNode(2);
    root1->right = new TreeNode(3);

    cout << "Test 1: " << sol.maxPathSum(root1) << "\n";  // Expected: 6 (2+1+3)

    // Test 2: With negative values
    //     -10
    //     /  \
    //    9   20
    //       /  \
    //      15   7
    TreeNode* root2 = new TreeNode(-10);
    root2->left = new TreeNode(9);
    root2->right = new TreeNode(20);
    root2->right->left = new TreeNode(15);
    root2->right->right = new TreeNode(7);

    cout << "Test 2: " << sol.maxPathSum(root2) << "\n";  // Expected: 42 (15+20+7)

    // Test 3: Single node
    TreeNode* root3 = new TreeNode(1);
    cout << "Test 3: " << sol.maxPathSum(root3) << "\n";  // Expected: 1

    // Test 4: All negative values
    //      -3
    //      /
    //     -2
    TreeNode* root4 = new TreeNode(-3);
    root4->left = new TreeNode(-2);

    cout << "Test 4: " << sol.maxPathSum(root4) << "\n";  // Expected: -2 (better than -3 or -3-2)

    // Test 5: Skewed tree with mix of positive and negative
    //       5
    //      / \
    //    -2   3
    TreeNode* root5 = new TreeNode(5);
    root5->left = new TreeNode(-2);
    root5->right = new TreeNode(3);

    cout << "Test 5: " << sol.maxPathSum(root5) << "\n";  // Expected: 8 (5+3, or -2+5+3=6, or 5+3=8)

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Tree:    1
 *         / \
 *        2   3
 *
 * maxGain(1):
 *   → maxGain(2):
 *      → maxGain(null) = 0 (left)
 *      → maxGain(null) = 0 (right)
 *      pathSum = 2 + max(0, 0) + max(0, 0) = 2
 *      maxSum = max(-∞, 2) = 2
 *      return 2 + max(0, 0) = 2
 *   leftGain = max(0, 2) = 2
 *
 *   → maxGain(3):
 *      → maxGain(null) = 0 (left)
 *      → maxGain(null) = 0 (right)
 *      pathSum = 3 + max(0, 0) + max(0, 0) = 3
 *      maxSum = max(2, 3) = 3
 *      return 3 + max(0, 0) = 3
 *   rightGain = max(0, 3) = 3
 *
 *   pathSum = 1 + max(0, 2) + max(0, 3) = 1 + 2 + 3 = 6
 *   maxSum = max(3, 6) = 6 ✓
 *   return 1 + max(2, 3) = 4
 *
 * Result: 6 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Forgetting global maxSum: Only returning gain values won't capture max path
 *    → Need separate variable to track global maximum
 * 2. Wrong gain calculation: Not using max(0, ...) for negative gains
 *    → Would include negative subtrees unnecessarily
 * 3. Returning wrong value: Returning pathSum instead of node.val + max(leftGain, rightGain)
 *    → Parent computation would be wrong (parent can't use both subtrees)
 * 4. Integer overflow: Path sums can exceed INT_MAX; use long long if needed
 * 5. Revisiting nodes: Correct approach visits each node once
 *
 * Key insight: Separation of concerns—
 * maxGain for parent computation (one subtree only)
 * pathSum for global maximum (both subtrees combined)
 * This elegant pattern solves a hard problem in O(n) time!
 */
