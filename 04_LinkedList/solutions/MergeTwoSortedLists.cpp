/*
 * PROBLEM   : Merge Two Sorted Lists
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/merge-two-sorted-lists/
 * DIFFICULTY: Easy
 * PATTERN   : Two Pointer Merge
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Merge two sorted linked lists into one sorted linked list and return the
 * head of the merged list.
 *
 * CONSTRAINTS:
 * - The lists may be empty
 * - Node values are sorted in non-decreasing order
 *
 * EDGE CASES:
 * - One or both lists empty
 * - Duplicate values
 * - Different lengths
 * - All values in one list smaller than the other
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
// Idea    : Copy both lists into an array, sort values, and rebuild a list.
// Time    : O((m + n) log(m + n))
// Space   : O(m + n)
// Why bad : Ignores the sorted structure of the inputs.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        vector<int> values;
        for (ListNode* current = list1; current != nullptr; current = current->next) {
            values.push_back(current->val);
        }
        for (ListNode* current = list2; current != nullptr; current = current->next) {
            values.push_back(current->val);
        }

        sort(values.begin(), values.end());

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
// APPROACH 2: OPTIMIZED Two Pointer Merge
// Idea    : Reuse nodes and always attach the smaller current node to the tail.
// Time    : O(m + n)
// Space   : O(1)
// ─────────────────────────────────────────────
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy;
        ListNode* tail = &dummy;

        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }

        tail->next = (list1 != nullptr) ? list1 : list2;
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
    ListNode* list1 = buildList({1, 2, 4});
    ListNode* list2 = buildList({1, 3, 4});
    ListNode* merged1 = sol.mergeTwoLists(list1, list2);
    assert((toVector(merged1) == vector<int>{1, 1, 2, 3, 4, 4}));

    // Test 2: One empty list
    ListNode* list3 = buildList({});
    ListNode* list4 = buildList({0});
    ListNode* merged2 = sol.mergeTwoLists(list3, list4);
    assert((toVector(merged2) == vector<int>{0}));

    // Test 3: Both empty
    ListNode* list5 = buildList({});
    ListNode* list6 = buildList({});
    ListNode* merged3 = sol.mergeTwoLists(list5, list6);
    assert(merged3 == nullptr);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : 1 -> 2 -> 4, 1 -> 3 -> 4
 * Step 1: Compare heads 1 and 1, attach either one first.
 * Step 2: Continue comparing the current heads of each list.
 * Step 3: When one list ends, attach the remainder of the other list.
 * Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4
 *
 * WHAT TO SAY IN INTERVIEW:
 * "Since both lists are sorted, I can merge them the same way merge sort does.
 *  I only advance the pointer from the smaller current node, so the total work
 *  is linear in the combined length."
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
