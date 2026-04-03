/*
 * PROBLEM   : Reverse Nodes in k-Group
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/reverse-nodes-in-k-group/
 * DIFFICULTY: Hard
 * PATTERN   : Group Reversal
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Reverse the nodes of a linked list k at a time and return the modified list.
 * If the number of nodes is not a multiple of k, the remaining nodes stay as
 * they are.
 *
 * CONSTRAINTS:
 * - 1 <= k <= number of nodes
 * - The list may be empty
 *
 * EDGE CASES:
 * - k = 1
 * - List length smaller than k
 * - List length exactly multiple of k
 * - Single node list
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
// Idea    : Copy values into a vector, reverse chunks of size k, then rebuild.
// Time    : O(n)
// Space   : O(n)
// Why bad : Uses extra memory and misses the linked list pointer challenge.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        vector<int> values;
        for (ListNode* current = head; current != nullptr; current = current->next) {
            values.push_back(current->val);
        }

        for (int start = 0; start + k <= (int)values.size(); start += k) {
            reverse(values.begin() + start, values.begin() + start + k);
        }

        ListNode dummy;
        ListNode* tail = &dummy;
        for (int value : values) {
            tail->next = new ListNode(value);
            tail = tail->next;
        }
        return dummy.next;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED In-place Group Reversal
// Idea    : Find each group of size k, reverse that segment in-place, and link
//           it back using a dummy head and group boundaries.
// Time    : O(n)
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
private:
    ListNode* getKthNode(ListNode* startNode, int k) {
        while (startNode != nullptr && k > 0) {
            startNode = startNode->next;
            --k;
        }
        return startNode;
    }

public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (head == nullptr || k <= 1) {
            return head;
        }

        ListNode dummy(0, head);
        ListNode* groupPrevious = &dummy;

        while (true) {
            ListNode* kthNode = getKthNode(groupPrevious, k);
            if (kthNode == nullptr) {
                break;
            }

            ListNode* groupNext = kthNode->next;
            ListNode* previous = groupNext;
            ListNode* current = groupPrevious->next;

            while (current != groupNext) {
                ListNode* nextNode = current->next;
                current->next = previous;
                previous = current;
                current = nextNode;
            }

            ListNode* newGroupTail = groupPrevious->next;
            groupPrevious->next = kthNode;
            groupPrevious = newGroupTail;
        }

        return dummy.next;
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
    ListNode* result1 = sol.reverseKGroup(head1, 2);
    assert((toVector(result1) == vector<int>{2, 1, 4, 3, 5}));

    // Test 2: Group size larger than list
    ListNode* head2 = buildList({1, 2});
    ListNode* result2 = sol.reverseKGroup(head2, 3);
    assert((toVector(result2) == vector<int>{1, 2}));

    // Test 3: k = 1
    ListNode* head3 = buildList({1, 2, 3});
    ListNode* result3 = sol.reverseKGroup(head3, 1);
    assert((toVector(result3) == vector<int>{1, 2, 3}));

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : 1 -> 2 -> 3 -> 4 -> 5, k = 2
 * Step 1: Identify the first group [1, 2].
 * Step 2: Reverse the group in-place and connect it to the next segment.
 * Step 3: Repeat for [3, 4].
 * Step 4: Leave the final node 5 unchanged.
 * Output: 2 -> 1 -> 4 -> 3 -> 5
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I process the list in chunks of size k. For each chunk, I first verify the
 *  chunk exists, then reverse its pointers in place and reconnect the chunk
 *  boundaries using a dummy head."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 35–45 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
