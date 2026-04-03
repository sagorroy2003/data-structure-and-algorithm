/*
 * PROBLEM   : Min Stack
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/min-stack/
 * DIFFICULTY: Medium
 * PATTERN   : Auxiliary Stack
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Design a stack that supports push, pop, top, and retrieving the minimum
 * element in constant time.
 *
 * CONSTRAINTS:
 * - Operations count is up to 3 * 10^4
 * - Values may be negative
 *
 * EDGE CASES:
 * - Duplicate minimum values
 * - Single element stack
 * - Pop until empty
 * - Negative numbers
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Re-scan the full stack every time min is requested.
// Time    : push/pop O(1), getMin O(n)
// Space   : O(n)
// Why bad : Minimum query is too slow.
// ─────────────────────────────────────────────
/*
class MinStack_Brute {
private:
    vector<int> values;

public:
    void push(int val) {
        values.push_back(val);
    }

    void pop() {
        values.pop_back();
    }

    int top() {
        return values.back();
    }

    int getMin() {
        return *min_element(values.begin(), values.end());
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Auxiliary Stack
// Idea    : Track the minimum seen so far at each depth using a parallel stack.
// Time    : O(1) for all operations
// Space   : O(n)
// ─────────────────────────────────────────────
class MinStack {
private:
    stack<int> valueStack;
    stack<int> minimumStack;

public:
    void push(int val) {
        valueStack.push(val);
        if (minimumStack.empty()) {
            minimumStack.push(val);
        } else {
            minimumStack.push(min(val, minimumStack.top()));
        }
    }

    void pop() {
        valueStack.pop();
        minimumStack.pop();
    }

    int top() {
        return valueStack.top();
    }

    int getMin() {
        return minimumStack.top();
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    MinStack minStack;

    // Test 1: Normal case
    minStack.push(-2);
    minStack.push(0);
    minStack.push(-3);
    assert(minStack.getMin() == -3);
    minStack.pop();
    assert(minStack.top() == 0);
    assert(minStack.getMin() == -2);

    // Test 2: Duplicate minimum
    minStack.push(-2);
    assert(minStack.getMin() == -2);

    // Test 3: Single element state already exercised
    MinStack single;
    single.push(5);
    assert(single.top() == 5);
    assert(single.getMin() == 5);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : push(-2), push(0), push(-3), getMin()
 * Step 1: valueStack = [-2], minimumStack = [-2]
 * Step 2: valueStack = [-2, 0], minimumStack = [-2, -2]
 * Step 3: valueStack = [-2, 0, -3], minimumStack = [-2, -2, -3]
 * Step 4: getMin() returns -3
 * Output: -3
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I store the running minimum at each depth of the stack, so min queries do
 *  not need to scan the whole structure. That makes every operation constant
 *  time with linear auxiliary space."
 *
 * ─────────────────────────────────────────────
 * FAILURE ANALYSIS (fill this after solving)
 * ─────────────────────────────────────────────
 * Time taken           : ___ min (target: 20–25 min)
 * What went wrong      :
 * Pattern I missed     :
 * Key insight I lacked :
 * What I'll do differently next time :
 * Confidence level     : [ ] Low   [ ] Medium   [ ] High
 */
