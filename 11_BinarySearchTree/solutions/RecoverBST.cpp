/*
 * PROBLEM   : Recover Binary Search Tree
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/recover-binary-search-tree/
 * DIFFICULTY: Hard
 * PATTERN   : Inorder Traversal + Node Swapping Detection
 * TARGET    : 38 minutes
 *
 * Two elements of a BST are swapped by mistake.
 * Recover the tree without changing its structure.
 * Do this in one pass with O(h) space (constant space for detecting violations).
 *
 * Example:     1
 *             /
 *            3
 *           /
 *          2
 * (Should be 1,2,3 but 2 and 3 are swapped)
 * After recovery:
 *             1
 *            /
 *           2
 *          /
 *         3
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
 * APPROACH 1: COLLECT ALL VALUES AND SORT (Straightforward but Wrong)
 * ────────────────────────────────────────────────────────────────────
 * 1. Inorder traversal into array
 * 2. Sort array
 * 3. Second inorder traversal, assign sorted values back
 * Time: O(n log n) for sorting
 * Space: O(n) for array
 * Issue: Violates "constant space" constraint (though restores ordering)
 */

/*
 * APPROACH 2: INORDER TRAVERSAL WITH VIOLATION DETECTION (Optimal)
 * ─────────────────────────────────────────────────────────────────
 * Key insight: Inorder traversal of BST should be strictly increasing.
 * Find where violation occurs.
 * Case 1: Two swapped nodes are adjacent (violation at one place)
 *   Example: 1, 3, 2, 4 → violation between 3 and 2
 *   Swap nodes 3 and 2
 * Case 2: Two swapped nodes are not adjacent (two violations)
 *   Example: 1, 4, 3, 2 → violation at (4,3) and (2,1)
 *   Record first violation's first node, second violation's second node
 *   Swap those two nodes
 *
 * Algorithm:
 * 1. Do inorder traversal, track previous node
 * 2. If current < previous: violation found
 *    - If first violation: mark prev as first node
 *    - If second violation: mark curr as second node
 * 3. After traversal, swap first and second nodes' values
 *
 * Time: O(n) single inorder pass
 * Space: O(h) recursion stack (no extra array)
 */

class Solution {
private:
    TreeNode* first = nullptr;   // First node of swap violation
    TreeNode* second = nullptr;  // Second node of swap violation
    TreeNode* prev = nullptr;    // Previous node in inorder sequence

    void inorderTraverse(TreeNode* node) {
        if (!node) return;

        // Traverse left
        inorderTraverse(node->left);

        // Process current node: check for inorder violation
        if (prev && prev->val > node->val) {
            // Violation: prev > current (should be prev < current)
            if (!first) {
                // First violation found
                first = prev;  // Previous node is too large
            }
            // Always update second (might be updated on second violation)
            second = node;     // Current node is too small
        }
        prev = node;

        // Traverse right
        inorderTraverse(node->right);
    }

public:
    void recoverTree(TreeNode* root) {
        // Find the two nodes
        inorderTraverse(root);

        // Swap their values
        if (first && second) {
            swap(first->val, second->val);
        }
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Adjacent swapped nodes
    //     1        (3 and 2 swapped)
    //    /
    //   3 (should be 2)
    //  /
    // 2 (should be 3)
    TreeNode* root1 = new TreeNode(1);
    root1->left = new TreeNode(3);
    root1->left->left = new TreeNode(2);

    sol.recoverTree(root1);
    cout << "Test 1: After recovery, inorder should be 2,1,3\n";
    cout << "  root.left.val = " << root1->left->val << " (expected 2)\n";
    cout << "  root.left.left.val = " << root1->left->left->val << " (expected 3)\n";

    // Test 2: Non-adjacent swapped nodes
    //       3
    //      / \
    //     1   4  (2 and 3 swapped)
    //    / \
    //   2   5
    // Should be: 2 at root, 3 at left child
    TreeNode* root2 = new TreeNode(3);
    root2->left = new TreeNode(1);
    root2->right = new TreeNode(4);
    root2->left->left = new TreeNode(2);
    root2->left->right = new TreeNode(5);
    // Inorder: 2, 1, 5, 3, 4 → should be 2, 1, 3, 4, 5
    // Violations: 5 > 3 (first), 2 > 1 (false, skip)
    // Actually: prev=5 > node=3 (first violation, first=5, second=3)

    sol.recoverTree(root2);
    cout << "Test 2: After recovery\n";
    cout << "  root.val = " << root2->val << " (swapped with something)\n";

    // Test 3: Swapped at leaves
    //       4
    //      / \
    //     2   6
    //    / \ / \
    //   1  3 5  7  (5 and 7 swapped positions conceptually, but here 3 and 5 might be swapped)
    TreeNode* root3 = new TreeNode(4);
    root3->left = new TreeNode(2);
    root3->right = new TreeNode(6);
    root3->left->left = new TreeNode(1);
    root3->left->right = new TreeNode(3);
    root3->right->left = new TreeNode(7);  // Should be 5
    root3->right->right = new TreeNode(5); // Should be 7

    sol.recoverTree(root3);
    cout << "Test 3: Check root.right.left and root.right.right\n";
    cout << "  root.right.left = " << root3->right->left->val << " (expected 5)\n";
    cout << "  root.right.right = " << root3->right->right->val << " (expected 7)\n";

    // Test 4: Single node (no swap possible)
    TreeNode* root4 = new TreeNode(1);
    sol.recoverTree(root4);
    cout << "Test 4: Single node remains: " << root4->val << " (expected 1)\n";

    // Test 5: Two nodes swapped
    //     2
    //    /
    //   1  (should be swapped)
    TreeNode* root5 = new TreeNode(2);
    root5->left = new TreeNode(1);

    sol.recoverTree(root5);
    cout << "Test 5: After recovery\n";
    cout << "  root.val = " << root5->val << " (expected 1)\n";
    cout << "  root.left.val = " << root5->left->val << " (expected 2)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: [1, 3, null, null, 2]
 *     1
 *    /
 *   3
 *  /
 * 2
 *
 * inorderTraverse(node=1):
 *   → inorderTraverse(node=3):
 *      → inorderTraverse(node=2):
 *         → inorderTraverse(node=null): return
 *         Process node=2: prev=null, so no violation
 *         prev = 2
 *         → inorderTraverse(node=null): return
 *      Process node=3: prev=2
 *         2 > 3? NO, no violation
 *         prev = 3
 *      → inorderTraverse(node=null): return
 *   Process node=1: prev=3
 *      3 > 1? YES, violation!
 *      first is null? YES → first = 3
 *      second = 1
 *      prev = 1
 *   → inorderTraverse(node=null): return
 *
 * After traversal: first = 3 (node), second = 1 (node)
 * Swap: 3 <-> 1
 * Result: 1, 3 → 1, 1 
 * Wait, we swap VALUES: 3.val <-> 1.val
 * Before: 1(val=1), 3(val=3)
 * After: 1(val=3), 3(val=1)
 * Tree structure:
 *     3 (was 1, now 3)
 *    /
 *   1 (was 3, now 1)
 *  /
 * 2
 *
 * Inorder: 2, 1, 3 ✓ (sorted!)
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Only checking one violation: When non-adjacent nodes swapped,
 *    need to detect both violations and record correct pairs
 * 2. Wrong node assignment: Assigning wrong nodes as first/second
 * 3. Forgetting prev update: If prev not updated, traversal logic breaks
 * 4. Modifying tree structure: Should only swap VALUES, not pointers
 * 5. Not handling adjacent case: First violation might be the only one (adjacent swap)
 *
 * Key insight: Two violations in inorder sequence precisely locate the swapped nodes—
 * first violation's previous node and second violation's current node are the culprits!
 */
