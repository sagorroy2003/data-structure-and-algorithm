/*
 * PROBLEM   : Insert into a Binary Search Tree
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/insert-into-a-binary-search-tree/
 * DIFFICULTY: Easy
 * PATTERN   : BST Insert
 * TARGET    : 11 minutes
 *
 * Given the root node of a binary search tree (BST) and a value to insert into the tree,
 * return the root of the BST after the insertion. The new node should be inserted
 * to maintain the BST property (left < root < right).
 *
 * Example:  4        Insert 5     →      4
 *          /  \                          /  \
 *         2    6                        2    6
 *        / \                           / \   /
 *       1   3                         1   3 5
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
 * APPROACH 1: BRUTE FORCE (Non-recursive manual traversal)
 * ───────────────────────────────────────────────────────
 * 1. Start at root
 * 2. While not at null: compare val with node's value
 *    - If val < node's val: go left
 *    - If val > node's val: go right
 * 3. When reaching null, insert new node there
 * Time: O(h) where h = height (average O(log n), worst O(n))
 * Space: O(1) only pointers
 */

/*
 * APPROACH 2: RECURSIVE INSERTION (Optimal)
 * ──────────────────────────────────────────
 * Base case: if root is null, return new TreeNode(val)
 * Recursion:
 *   - If val < root.val, recursively insert into left subtree
 *   - If val > root.val, recursively insert into right subtree
 *   - If val == root.val, don't insert (or insert based on problem rules)
 * Return root with updated subtree
 *
 * Time: O(h) — traverse depth of tree
 * Space: O(h) — recursion stack
 *
 * Elegance: No manual loop, maintains pointer correctness automatically.
 */

class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        // Base case: empty subtree, create new node
        if (!root) {
            return new TreeNode(val);
        }

        // Recursion: insert into appropriate subtree
        if (val < root->val) {
            root->left = insertIntoBST(root->left, val);
        } else if (val > root->val) {
            root->right = insertIntoBST(root->right, val);
        }
        // If val == root->val, we don't insert duplicate (problem specifies unique values)

        return root;
    }
};

/*
 * ALTERNATIVE APPROACH 3: ITERATIVE INSERTION
 * ────────────────────────────────────────────
 * Same logic as brute force but cleaner pointer handling:
 * 1. Track parent pointer
 * 2. Traverse to find insertion point
 * 3. Link new node at correct parent
 */

class SolutionIterative {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (!root) return new TreeNode(val);

        TreeNode* curr = root;
        while (true) {
            if (val < curr->val) {
                if (!curr->left) {
                    curr->left = new TreeNode(val);
                    break;
                }
                curr = curr->left;
            } else {
                if (!curr->right) {
                    curr->right = new TreeNode(val);
                    break;
                }
                curr = curr->right;
            }
        }

        return root;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;
    SolutionIterative solIter;

    // Test 1: Insert into right subtree
    //      4
    //     / \
    //    2   6
    //   / \
    //  1   3
    // Insert 5 → 5 goes to left of 6
    TreeNode* root1 = new TreeNode(4);
    root1->left = new TreeNode(2);
    root1->right = new TreeNode(6);
    root1->left->left = new TreeNode(1);
    root1->left->right = new TreeNode(3);

    TreeNode* result1 = sol.insertIntoBST(root1, 5);
    cout << "Test 1: Recursive insert 5. Right child of 6 should be 5.\n";
    cout << "  6.left = " << (result1->right->left ? result1->right->left->val : -1) << " (expected 5)\n";

    // Test 2: Insert into left subtree
    TreeNode* root2 = new TreeNode(4);
    root2->left = new TreeNode(2);
    root2->right = new TreeNode(6);
    root2->left->left = new TreeNode(1);
    root2->left->right = new TreeNode(3);

    TreeNode* result2 = sol.insertIntoBST(root2, 0);
    cout << "Test 2: Insert 0. Left child of 1 should be 0.\n";
    cout << "  1.left = " << (result2->left->left->left ? result2->left->left->left->val : -1) << " (expected 0)\n";

    // Test 3: Insert into empty tree
    TreeNode* result3 = sol.insertIntoBST(nullptr, 5);
    cout << "Test 3: Insert into null tree. Root should be 5.\n";
    cout << "  Root val = " << result3->val << " (expected 5)\n";

    // Test 4: Insert at root level (becomes new root's child)
    TreeNode* root4 = new TreeNode(10);
    TreeNode* result4 = sol.insertIntoBST(root4, 5);
    cout << "Test 4: Insert 5 into [10]. Should be left child of 10.\n";
    cout << "  10.left = " << result4->left->val << " (expected 5)\n";

    // Test 5: Iterative approach
    TreeNode* root5 = new TreeNode(4);
    root5->left = new TreeNode(2);
    TreeNode* result5 = solIter.insertIntoBST(root5, 3);
    cout << "Test 5: Iterative insert 3 into [4,2]. Should be right child of 2.\n";
    cout << "  2.right = " << result5->left->right->val << " (expected 3)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: root = [4,2,6,1,3], val = 5
 *      4
 *     / \
 *    2   6
 *   / \
 *  1   3
 *
 * insertIntoBST(node=4, val=5):
 *   5 < 4? NO
 *   5 > 4? YES → recurse on right subtree
 *   → insertIntoBST(node=6, val=5):
 *      5 < 6? YES → recurse on left subtree
 *      → insertIntoBST(node=null, val=5):
 *         root is null → return new TreeNode(5) ✓
 *      node.left = new TreeNode(5) ✓
 *      return 6
 *   node.right = 6 (already set)
 *   return 4
 *
 * Result:
 *      4
 *     / \
 *    2   6
 *   / \ /
 *  1  3 5 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Not returning updated root: Forgetting to return result of recursive call
 *    → Parent pointers not updated correctly
 * 2. Wrong comparison: Using > instead of < for left subtree
 * 3. Not handling null root: Forgetting base case
 * 4. Modifying tree during recursion: If BST not properly maintained
 * 5. Duplicate insertion: Problem may or may not allow duplicates; verify requirements
 *
 * Key insight: Recursive BST insertion is elegant—
 * by returning the new node from base case and assigning to parent,
 * we automatically maintain all pointer connections!
 */
