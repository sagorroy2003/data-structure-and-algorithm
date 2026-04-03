/*
 * PROBLEM   : Find Median from Data Stream
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/find-the-median-of-a-data-stream/
 * DIFFICULTY: Hard
 * PATTERN   : Two Heaps (Max-Heap + Min-Heap)
 * TARGET    : 38 minutes
 *
 * Implement a MedianFinder class that:
 * - addNum(int num): Adds a number to the data stream
 * - findMedian(): Returns the median of all numbers added so far
 *
 * Median: middle value in sorted array (if odd n, middle;
 * if even n, average of two middle values).
 *
 * Constraints: addNum and findMedian must be efficient.
 * Naive approach of maintaining sorted list: O(n) for insertion.
 *
 * Example:
 * addNum(1) → findMedian() = 1.0
 * addNum(2) → findMedian() = 1.5
 * addNum(3) → findMedian() = 2.0
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: MAINTAINING SORTED ARRAY (Suboptimal)
 * ──────────────────────────────────────────────────
 * Maintain sorted list, insert new number in correct position.
 * findMedian: access middle element(s).
 * addNum: O(n) insertion (binary search finds position, but shifting array is O(n))
 * findMedian: O(1) for odd n, O(1) for even n
 * Space: O(n)
 */

/*
 * APPROACH 2: TWO HEAPS (Optimal)
 * ─────────────────────────────────
 * Key insight: Split numbers into two halves:
 * - maxHeap: stores smaller half (max-heap, so max is at top = largest of small half)
 * - minHeap: stores larger half (min-heap, so min is at top = smallest of large half)
 *
 * Invariant:
 * - size(maxHeap) = size(minHeap) OR size(maxHeap) = size(minHeap) + 1
 * - All elements in maxHeap ≤ all elements in minHeap
 *
 * addNum(num):
 * 1. Add to max-heap (stores smaller half)
 * 2. Balance heaps:
 *    - If maxHeap.top() > minHeap.top(), move max to min
 *    - If size(maxHeap) > size(minHeap) + 1, move top of maxHeap to minHeap
 *
 * findMedian():
 * - If odd count: return maxHeap.top()
 * - If even count: return (maxHeap.top() + minHeap.top()) / 2.0
 *
 * Time:
 * - addNum: O(log n) — heap operations
 * - findMedian: O(1) — just access tops
 * Space: O(n) total for both heaps
 */

class MedianFinder {
private:
    // Max-heap for smaller half
    priority_queue<int> maxHeap;
    // Min-heap for larger half
    priority_queue<int, vector<int>, greater<int>> minHeap;

public:
    void addNum(int num) {
        // Always add to max-heap first
        maxHeap.push(num);

        // Ensure max-heap.top() ≤ min-heap.top()
        if (!minHeap.empty() && maxHeap.top() > minHeap.top()) {
            int temp = maxHeap.top();
            maxHeap.pop();
            minHeap.push(temp);

            temp = minHeap.top();
            minHeap.pop();
            maxHeap.push(temp);
        }

        // Balance sizes: maxHeap size = minHeap size OR minHeap size + 1
        if (maxHeap.size() > minHeap.size() + 1) {
            int temp = maxHeap.top();
            maxHeap.pop();
            minHeap.push(temp);
        }
    }

    double findMedian() {
        if (maxHeap.size() == minHeap.size()) {
            // Even number of elements
            return (maxHeap.top() + minHeap.top()) / 2.0;
        } else {
            // Odd number of elements, maxHeap has one more
            return maxHeap.top();
        }
    }
};

/*
 * TEST CASES
 */
int main() {
    // Test 1: Simple example
    {
        MedianFinder mf;
        mf.addNum(1);
        cout << "Test 1a: After adding 1: " << mf.findMedian() << " (expected 1.0)\n";

        mf.addNum(2);
        cout << "Test 1b: After adding 2: " << mf.findMedian() << " (expected 1.5)\n";

        mf.addNum(3);
        cout << "Test 1c: After adding 3: " << mf.findMedian() << " (expected 2.0)\n";
    }

    // Test 2: Even elements
    {
        MedianFinder mf;
        mf.addNum(1);
        mf.addNum(2);
        mf.addNum(3);
        mf.addNum(4);
        cout << "Test 2: [1,2,3,4] median: " << mf.findMedian() << " (expected 2.5)\n";
    }

    // Test 3: Negative numbers
    {
        MedianFinder mf;
        mf.addNum(-1);
        mf.addNum(0);
        mf.addNum(1);
        cout << "Test 3: [-1,0,1] median: " << mf.findMedian() << " (expected 0.0)\n";
    }

    // Test 4: Unsorted input
    {
        MedianFinder mf;
        mf.addNum(5);
        mf.addNum(1);
        mf.addNum(3);
        cout << "Test 4a: After [5,1,3]: " << mf.findMedian() << " (expected 3.0)\n";

        mf.addNum(2);
        cout << "Test 4b: After [5,1,3,2]: " << mf.findMedian() << " (expected 2.5)\n";
    }

    // Test 5: Duplicate elements
    {
        MedianFinder mf;
        mf.addNum(2);
        mf.addNum(2);
        mf.addNum(2);
        cout << "Test 5: [2,2,2] median: " << mf.findMedian() << " (expected 2.0)\n";
    }

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Sequence: addNum(1), addNum(2), addNum(3), findMedian()
 *
 * addNum(1):
 *   maxHeap.push(1) → [1]
 *   minHeap empty, skip balance
 *   maxHeap.size() = 1, minHeap.size() = 0, balanced
 *
 * addNum(2):
 *   maxHeap.push(2) → [2, 1] (max-heap, 2 at top)
 *   minHeap empty, skip cross-swap
 *   maxHeap.size() = 2, minHeap.size() = 0
 *   2 > 0+1? YES, rebalance: move 2 from maxHeap to minHeap
 *   maxHeap: [1], minHeap: [2]
 *
 * addNum(3):
 *   maxHeap.push(3) → [3, 1]
 *   minHeap.top() = 2, maxHeap.top() = 3
 *   3 > 2? YES, swap: move 3 from max to min, move 2 from min to max
 *   maxHeap: [2, 1], minHeap: [3]
 *   maxHeap.size() = 2, minHeap.size() = 1, balanced
 *
 * findMedian():
 *   maxHeap.size() = 2, minHeap.size() = 1
 *   Odd total (3), maxHeap has one more
 *   Return maxHeap.top() = 2 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong heap type: Using max-heap for large half or min-heap for small half
 *    → Median calculation breaks
 * 2. Not balancing heaps: Skipping size rebalancing
 *    → Median accessed from wrong heap
 * 3. Not maintaining ordering: Forgetting cross-swap of tops
 *    → Large elements leak into small half
 * 4. Integer division: Using (max + min) / 2 instead of / 2.0
 *    → Loses decimal precision for even case
 * 5. Off-by-one in size check: Using size() > size()+1 vs > size()+2
 *
 * Key insight: Two heaps elegantly solve streaming median—
 * maxHeap maintains balance and smaller half,
 * minHeap maintains larger half. Tops give instant median access!
 */
