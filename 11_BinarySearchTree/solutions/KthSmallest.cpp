/*
 * PROBLEM   : Kth Smallest Element in a BST
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/kth-smallest-element-in-a-bst/
 * DIFFICULTY: Medium
 * PATTERN   : Inorder Traversal + Count
 * TARGET    : 20 minutes
 *
 * Given the root of a binary search tree, and an integer k,
 * return the kth smallest value (1-indexed) of all values of the tree nodes.
 *
 * Example:    3
 *            / \
 *           1   4
 *            \
 *             2
 * For k = 1, output: 1
 * For k = 3, output: 2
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
 * APPROACH 1: FULL INORDER TRAVERSAL (Simple)
 * ────────────────────────────────────────────
 * 1. Do inorder traversal of entire BST (yields sorted sequence)
 * 2. Return the kth element
 * Time: O(n) — traverse all nodes
 * Space: O(n) — store all values in array
 *
 * Works well for small trees; wastes effort if k << n.
 */

/*
 * APPROACH 2: EARLY TERMINATION INORDER (Optimal)
 * ────────────────────────────────────────────────
 * Key insight: Inorder traversal visits nodes in sorted order.
 * Count nodes as we traverse; return when count == k.
 *
 * Time: O(k) average; O(n) worst case
 * Space: O(h) — recursion stack for skewed trees, O(h) for balanced
 *
 * Elegance: No need to store all values, stop early.
 * Implementation: Use reference parameter to track count across recursive calls.
 */

class Solution {
private:
    int result = -1;
    int count = 0;

    void inorderHelper(TreeNode* node, int k) {
        if (!node || count >= k) return;

        // Traverse left subtree
        inorderHelper(node->left, k);

        // Process current node
        count++;
        if (count == k) {
            result = node->val;
            return;
        }

        // Traverse right subtree
        inorderHelper(node->right, k);
    }

public:
    int kthSmallest(TreeNode* root, int k) {
        inorderHelper(root, k);
        return result;
    }
};

/*
 * ALTERNATIVE APPROACH 3: ITERATIVE INORDER WITH STACK
 * ──────────────────────────────────────────────────────
 * Simulates recursion with explicit stack:
 * 1. Push all left children onto stack
 * 2. Pop, process, move to right
 * 3. Count increments on each pop
 *
 * Time: O(k) average; O(n) worst
 * Space: O(h) stack
 *
 * Advantage: Clear loop structure, explicit count management.
 */

class SolutionIterative {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        TreeNode* curr = root;

        while (curr || !st.empty()) {
            // Go to left-most node
            while (curr) {
                st.push(curr);
                curr = curr->left;
            }

            // Current is null, pop from stack
            curr = st.top();
            st.pop();

            // Process current node
            k--;
            if (k == 0) return curr->val;

            // Visit right subtree
            curr = curr->right;
        }

        return -1;  // Should not reach here if k is valid
    }
};

/*
 * APPROACH 4: AUGMENTED BST (Optimal for Multiple Queries)
 * ────────────────────────────────────────────────────────
 * If repeated kth smallest queries expected:
 * Store size of each subtree in node.
 * Navigate using subtree sizes.
 * Time: O(h) per query
 * Space: O(1) extra per node for subtree size
 *
 * Not implemented here due to problem constraints, but powerful pattern.
 */

/*
 * TEST CASES
 */
int main() {
    Solution sol;
    SolutionIterative solIter;

    // Test 1: Normal BST
    //      3
    //     / \
    //    1   4
    //     \
    //      2
    // Sorted: 1, 2, 3, 4
    TreeNode* root1 = new TreeNode(3);
    root1->left = new TreeNode(1);
    root1->right = new TreeNode(4);
    root1->left->right = new TreeNode(2);

    cout << "Test 1 (Recursive):\n";
    cout << "  k=1: " << sol.kthSmallest(root1, 1) << " (expected 1)\n";
    cout << "  k=2: " << sol.kthSmallest(root1, 2) << " (expected 2)\n";
    cout << "  k=3: " << sol.kthSmallest(root1, 3) << " (expected 3)\n";
    cout << "  k=4: " << sol.kthSmallest(root1, 4) << " (expected 4)\n";

    // Test 2: Iterative approach
    TreeNode* root2 = new TreeNode(3);
    root2->left = new TreeNode(1);
    root2->right = new TreeNode(4);
    root2->left->right = new TreeNode(2);

    cout << "Test 2 (Iterative):\n";
    cout << "  k=3: " << solIter.kthSmallest(root2, 3) << " (expected 3)\n";

    // Test 3: Single node
    TreeNode* root3 = new TreeNode(1);
    cout << "Test 3: k=1 for single node: " << sol.kthSmallest(root3, 1) << " (expected 1)\n";

    // Test 4: Skewed tree (acts like linked list)
    //  5
    // /
    //4
    //   /
    //  3
    // ...etc
    TreeNode* root4 = new TreeNode(5);
    root4->left = new TreeNode(4);
    root4->left->left = new TreeNode(3);
    root4->left->left->left = new TreeNode(2);
    root4->left->left->left->left = new TreeNode(1);

    cout << "Test 4 (Skewed): k=5: " << sol.kthSmallest(root4, 5) << " (expected 5)\n";

    // Test 5: All right children
    //    1
    //     \
    //      2
    //       \
    //        3
    TreeNode* root5 = new TreeNode(1);
    root5->right = new TreeNode(2);
    root5->right->right = new TreeNode(3);

    cout << "Test 5 (Right-skewed): k=2: " << sol.kthSmallest(root5, 2) << " (expected 2)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: root = [3,1,4,null,2], k = 3
 *      3
 *     / \
 *    1   4
 *     \
 *      2
 *
 * inorderHelper(node=3, k=3):
 *   count < 3, so continue
 *   → inorderHelper(node=1, k=3):
 *      → inorderHelper(node=null, k=3): return
 *      count++ → count=1 (current node 1)
 *      1 != 3, continue
 *      → inorderHelper(node=2, k=3):
 *         → inorderHelper(node=null, k=3): return
 *         count++ → count=2 (current node 2)
 *         2 != 3, continue
 *         → inorderHelper(node=null, k=3): return
 *   count++ → count=3 (current node 3)
 *   3 == 3 → result = 3, return ✓
 *   → inorderHelper(node=4, k=3):
 *      count >= 3, return
 *
 * Result: 3 ✓
 *
 * Inorder sequence visited: 1, 2, 3 (stopped at kth)
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Not stopping early: Traversing all nodes even after finding kth
 *    → O(n) instead of O(k)
 * 2. Wrong count initialization: Starting at 1 instead of 0
 * 3. Off-by-one: Returning at count == k-1 instead of count == k
 * 4. Not using pass-by-reference: Local count variable won't update across calls
 * 5. Forgetting null checks: May crash on null pointers
 *
 * Key insight: Inorder traversal + early termination elegantly solves
 * this by exploiting BST's sorted property and stopping as soon as kth found!
 */
