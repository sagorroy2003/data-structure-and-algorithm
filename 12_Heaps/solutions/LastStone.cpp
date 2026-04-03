/*
 * PROBLEM   : Last Stone Game
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/last-stone-game/
 * DIFFICULTY: Easy
 * PATTERN   : Max-Heap Simulation
 * TARGET    : 12 minutes
 *
 * You have an array of stones with positive integer weights.
 * In each turn:
 * 1. Choose the two heaviest stones (x, y where x >= y)
 * 2. Smash them together:
 *    - If x == y, both stones destroyed
 *    - If x > y, stone of weight x-y remains
 * 3. Continue until 1 or 0 stones remain
 * Return the weight of the last stone (or 0 if none remain)
 *
 * Example: [2, 7, 4, 1, 8, 1]
 * 7 and 4 collide → 3 remains, array: [2, 3, 1, 8, 1]
 * 8 and 3 collide → 5 remains, array: [2, 5, 1, 1]
 * 5 and 2 collide → 3 remains, array: [3, 1, 1]
 * 3 and 1 collide → 2 remains, array: [2, 1]
 * 2 and 1 collide → 1 remains
 * Return: 1
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: SIMULATE WITH MAX-HEAP (Optimal)
 * ──────────────────────────────────────────────
 * Use max-heap (priority_queue) to always access two heaviest stones in O(log n).
 * 1. Build max-heap from array
 * 2. While heap size >= 2:
 *    - Pop heaviest (x) and second heaviest (y)
 *    - If x > y, push x-y back
 * 3. Return heap.top() if not empty, else 0
 *
 * Time: O(n log n) — n pops/pushes, each O(log n)
 * Space: O(n) for heap
 *
 * Elegance: Max-heap naturally maintains heaviest stones at top.
 */

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        // Create max-heap (default priority_queue)
        priority_queue<int> maxHeap;

        for (int stone : stones) {
            maxHeap.push(stone);
        }

        // Simulate collisions until 1 or 0 stones remain
        while (maxHeap.size() > 1) {
            int first = maxHeap.top();
            maxHeap.pop();

            int second = maxHeap.top();
            maxHeap.pop();

            // If not equal, push difference back
            if (first > second) {
                maxHeap.push(first - second);
            }
        }

        // Return last stone weight or 0
        return maxHeap.empty() ? 0 : maxHeap.top();
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example from problem
    vector<int> stones1 = {2, 7, 4, 1, 8, 1};
    cout << "Test 1: " << sol.lastStoneWeight(stones1) << " (expected 1)\n";

    // Test 2: All same weight (all cancel out)
    vector<int> stones2 = {1, 1, 1, 1};
    cout << "Test 2: " << sol.lastStoneWeight(stones2) << " (expected 0)\n";

    // Test 3: Single stone
    vector<int> stones3 = {5};
    cout << "Test 3: " << sol.lastStoneWeight(stones3) << " (expected 5)\n";

    // Test 4: Two stones equal
    vector<int> stones4 = {3, 3};
    cout << "Test 4: " << sol.lastStoneWeight(stones4) << " (expected 0)\n";

    // Test 5: Descending order
    vector<int> stones5 = {5, 4, 3, 2, 1};
    // 5 vs 4 → 1 remains [3, 2, 1, 1]
    // 3 vs 2 → 1 remains [1, 1, 1]
    // 1 vs 1 → removed [1]
    cout << "Test 5: " << sol.lastStoneWeight(stones5) << " (expected 1)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: [2, 7, 4, 1, 8, 1]
 * Build max-heap: [8, 7, 4, 1, 2, 1] (heap structure, not array order)
 *
 * Iteration 1: Pop 8 and 7
 *   8 > 7 → push 1
 *   Heap: [4, 2, 1, 1, 1]
 *
 * Iteration 2: Pop 4 and 2
 *   4 > 2 → push 2
 *   Heap: [2, 1, 1, 1]
 *
 * Iteration 3: Pop 2 and 1
 *   2 > 1 → push 1
 *   Heap: [1, 1, 1]
 *
 * Iteration 4: Pop 1 and 1
 *   1 == 1 → don't push
 *   Heap: [1]
 *
 * Heap size = 1, exit loop
 * Return 1 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Using min-heap instead of max-heap: Would get wrong stones (smallest instead of largest)
 * 2. Not checking if heap is empty: Could crash on maxHeap.top()
 * 3. Logic error: Pushing difference even when equal (should not push if x==y)
 * 4. Wrong condition: Using while (size >= 1) instead of > 1, causing infinite loop
 * 5. Not popping both stones: Only processing one, causing incorrect simulation
 *
 * Key insight: Max-heap perfectly models "grab two heaviest" operation
 * without needing to search array. Pure heap-based simulation!
 */
