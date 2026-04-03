/*
 * PROBLEM   : Reverse Linked List
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/reverse-linked-list/
 * DIFFICULTY: Easy
 * PATTERN   : In-place Reversal
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Reverse a singly linked list and return the new head. The list must be
 * reversed in-place using pointer manipulation.
 *
 * CONSTRAINTS:
 * - 0 <= number of nodes <= 5 * 10^4
 * - -5 * 10^4 <= Node.val <= 5 * 10^4
 *
 * EDGE CASES:
 * - Empty list
 * - Single node list
 * - Two node list
 * - Long list
 */

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* nextNode) : val(x), next(nextNode) {}
};

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Copy values into a vector, then write them back in reverse order.
// Time    : O(n)
// Space   : O(n)
// Why bad : Uses extra memory and does not practice pointer reversal.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    ListNode* reverseList(ListNode* head) {
        vector<int> values;
        for (ListNode* current = head; current != nullptr; current = current->next) {
            values.push_back(current->val);
        }

        ListNode* current = head;
        for (int index = (int)values.size() - 1; index >= 0; --index) {
            current->val = values[index];
            current = current->next;
        }
        return head;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED In-place Reversal
// Idea    : Reverse the next pointers one node at a time using three pointers.
// Time    : O(n)
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* previous = nullptr;
        ListNode* current = head;

        while (current != nullptr) {
            ListNode* nextNode = current->next;
            current->next = previous;
            previous = current;
            current = nextNode;
        }

        return previous;
    }
};

static ListNode* buildList(const vector<int>& values) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int value : values) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return dummy.next;
}

static vector<int> toVector(ListNode* head) {
    vector<int> values;
    while (head != nullptr) {
        values.push_back(head->val);
        head = head->next;
    }
    return values;
}

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    ListNode* head1 = buildList({1, 2, 3, 4, 5});
    ListNode* reversed1 = sol.reverseList(head1);
    assert((toVector(reversed1) == vector<int>{5, 4, 3, 2, 1}));

    // Test 2: Single node
    ListNode* head2 = buildList({42});
    ListNode* reversed2 = sol.reverseList(head2);
    assert((toVector(reversed2) == vector<int>{42}));

    // Test 3: Empty list
    ListNode* head3 = buildList({});
    ListNode* reversed3 = sol.reverseList(head3);
    assert(reversed3 == nullptr);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : 1 -> 2 -> 3 -> NULL
 * Step 1: previous = NULL, current = 1
 * Step 2: Save next = 2, point 1 to previous
 * Step 3: Move previous to 1, current to 2
 * Step 4: Repeat until current becomes NULL
 * Output: 3 -> 2 -> 1 -> NULL
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I reverse the list by changing next pointers in place. I preserve the next
 *  node before rewiring, so I never lose access to the remaining list."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 10–15 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
