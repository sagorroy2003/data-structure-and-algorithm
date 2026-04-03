/*
 * PROBLEM   : Validate Binary Search Tree
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/validate-binary-search-tree/
 * DIFFICULTY: Medium
 * PATTERN   : BST Validation with Range
 * TARGET    : 21 minutes
 *
 * Given the root of a binary tree, determine if it is a valid binary search tree (BST).
 * A valid BST is defined as follows:
 * - The left subtree of a node contains only nodes with values < node.val
 * - The right subtree of a node contains only nodes with values > node.val
 * - Both left and right subtrees must also be valid BSTs
 *
 * Example: [2, 1, 3] → true (valid BST)
 * Example: [5, 1, 4, null, null, 3, 6] → false (4 ≮ 5, 3 ≮ 5)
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
 * APPROACH 1: NAIVE — Check Only Parent-Child Relationship
 * ──────────────────────────────────────────────────────────
 * For each node, verify left.val < node.val and right.val > node.val.
 * WRONG! Violates BST rule: left subtree must ALL be < node.val
 * Example: [5, 1, 4, null, null, 3, 6] — node 4's right subtree contains 6,
 *          which is valid locally, but 3 is in right subtree of 5 (violates rule).
 * Time: O(n) but incorrect
 */

/*
 * APPROACH 2: RANGE-BASED VALIDATION (Optimal)
 * ──────────────────────────────────────────────
 * Key idea: Track valid range for each node.
 * For root, range is (-∞, ∞).
 * For each node:
 *  - Value must be in [min, max]
 *  - Left child range: [min, node.val)
 *  - Right child range: (node.val, max]
 *
 * Why? Propagating bounds ensures all ancestors' constraints are satisfied.
 *
 * Time: O(n) — visit each node once
 * Space: O(h) — recursion stack for tree height
 */

class Solution {
private:
    bool validateBST(TreeNode* node, long long minVal, long long maxVal) {
        // Base case: null node is valid
        if (!node) return true;

        // Current node must be in range [minVal, maxVal]
        if (node->val <= minVal || node->val >= maxVal) {
            return false;
        }

        // Recursively validate left (range: [minVal, node->val])
        // and right (range: [node->val, maxVal])
        return validateBST(node->left, minVal, node->val) &&
               validateBST(node->right, node->val, maxVal);
    }

public:
    bool isValidBST(TreeNode* root) {
        // Use long long to handle INT_MIN and INT_MAX edge cases
        return validateBST(root, LLONG_MIN, LLONG_MAX);
    }
};

/*
 * ALTERNATIVE APPROACH 3: INORDER TRAVERSAL
 * ────────────────────────────────────────────
 * Key property: Inorder traversal of BST yields sorted sequence.
 * Strategy: Do inorder traversal, verify each element > previous.
 *
 * Time: O(n)
 * Space: O(h) recursion stack
 *
 * Tricky part: Need to track previous value across recursive calls.
 * Use pass-by-reference or global variable.
 */

class SolutionInorder {
private:
    long long prevVal = LLONG_MIN;

    bool inorderTraverse(TreeNode* node) {
        if (!node) return true;

        // Traverse left subtree
        if (!inorderTraverse(node->left)) return false;

        // Check current node: must be > previous in inorder sequence
        if (node->val <= prevVal) return false;
        prevVal = node->val;

        // Traverse right subtree
        return inorderTraverse(node->right);
    }

public:
    bool isValidBST(TreeNode* root) {
        return inorderTraverse(root);
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;
    SolutionInorder solInorder;

    // Test 1: Valid balanced BST
    //      2
    //     / \
    //    1   3
    TreeNode* root1 = new TreeNode(2);
    root1->left = new TreeNode(1);
    root1->right = new TreeNode(3);

    cout << "Test 1 (Range):   " << (sol.isValidBST(root1) ? "true" : "false") << "\n";  // Expected: true
    cout << "Test 1 (Inorder): " << (solInorder.isValidBST(root1) ? "true" : "false") << "\n";

    // Test 2: Invalid — right subtree has value less than root
    //      5
    //     / \
    //    1   4
    //       / \
    //      3   6
    TreeNode* root2 = new TreeNode(5);
    root2->left = new TreeNode(1);
    root2->right = new TreeNode(4);
    root2->right->left = new TreeNode(3);
    root2->right->right = new TreeNode(6);

    cout << "Test 2: " << (sol.isValidBST(root2) ? "true" : "false") << "\n";  // Expected: false (3 < 5 but in right subtree)

    // Test 3: Single node
    TreeNode* root3 = new TreeNode(1);
    cout << "Test 3: " << (sol.isValidBST(root3) ? "true" : "false") << "\n";  // Expected: true

    // Test 4: Null tree
    cout << "Test 4: " << (sol.isValidBST(nullptr) ? "true" : "false") << "\n";  // Expected: true

    // Test 5: Equal values (invalid)
    //      1
    //     / \
    //    1   1
    TreeNode* root5 = new TreeNode(1);
    root5->left = new TreeNode(1);
    root5->right = new TreeNode(1);

    cout << "Test 5: " << (sol.isValidBST(root5) ? "true" : "false") << "\n";  // Expected: false

    // Test 6: Edge case with INT_MIN and INT_MAX
    TreeNode* root6 = new TreeNode(INT_MAX);
    cout << "Test 6: " << (sol.isValidBST(root6) ? "true" : "false") << "\n";  // Expected: true

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Tree:    5
 *         / \
 *        1   4
 *           / \
 *          3   6
 *
 * validateBST(5, LLONG_MIN, LLONG_MAX):
 *   5 in range? YES (LLONG_MIN < 5 < LLONG_MAX)
 *   → validateBST(1, LLONG_MIN, 5):
 *      1 in range? YES (LLONG_MIN < 1 < 5)
 *      → validateBST(null, ...) = true
 *      → validateBST(null, ...) = true
 *      → return true
 *   → validateBST(4, 5, LLONG_MAX):
 *      4 in range [5, LLONG_MAX]? NO (4 is NOT > 5)
 *      → return false
 *   → return false ✓ (correctly identifies invalid BST)
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong comparison operators: Using <= instead of < on bounds
 *    → Would incorrectly reject valid trees with equal values at boundaries
 * 2. Not updating range: Just checking left.val < node.val
 *    → Fails on sneaky cases where grandchildren violate BST
 * 3. Integer overflow: Using int for bounds; use long long for INT_MIN/INT_MAX edge cases
 * 4. Inorder approach: Forgetting to track previous value properly
 *    → May pass incomplete validation
 *
 * Key insight: Range-based validation elegantly ensures BST property—
 * by propagating bounds, we catch violations anywhere in subtree!
 */
