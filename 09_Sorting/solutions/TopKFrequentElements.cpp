/*
 * PROBLEM   : Top K Frequent Elements
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/top-k-frequent-elements/
 * DIFFICULTY: Hard
 * PATTERN   : Min-Heap / Bucket Sort
 * TARGET    : 40 minutes
 *
 * Given an integer array nums and an integer k, return the k most frequent elements.
 * You may return the answer in any order.
 *
 * Example: [1, 1, 1, 2, 2, 3], k = 2 → [1, 2]
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: NAIVE SORT (Suboptimal)
 * ────────────────────────────────────
 * 1. Count frequency of all elements (hash map)
 * 2. Sort all (element, frequency) pairs by frequency descending
 * 3. Return top k elements
 * Time: O(n log n) — dominated by sort of n unique elements
 * Space: O(n) — hash map + sorted result
 *
 * Issue: We only need top k, but we sort all n unique elements.
 * Better: Use a min-heap of size k.
 */

/*
 * APPROACH 2: MIN-HEAP OF SIZE K (Optimized)
 * ──────────────────────────────────────────
 * Maintain a min-heap of the k most frequent elements.
 * 1. Count frequencies using unordered_map
 * 2. Iterate through frequency map:
 *    - If heap size < k: add element to heap
 *    - Else if current frequency > heap.top().frequency: remove min, add current
 * 3. Return heap contents
 *
 * Why min-heap? We need to track top k by frequency.
 * A min-heap lets us efficiently remove the smallest (least frequent)
 * among the k candidates when we find a more frequent element.
 *
 * Time: O(n + m log k) where n = array size, m = unique elements
 *       Frequency counting: O(n)
 *       Heap operations: O(m log k) in worst case
 * Space: O(m + k) — hash map for frequencies, min-heap of size k
 *
 * For most cases: m << n, so O(m log k) << O(n log n).
 */

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // STEP 1: Count frequencies
        unordered_map<int, int> freq;
        for (int num : nums) {
            freq[num]++;
        }

        // STEP 2: Min-heap to track top k
        // Pair: (frequency, element)
        // Min-heap means smallest frequency is at top
        auto cmp = [](const pair<int, int>& a, const pair<int, int>& b) {
            return a.first > b.first;  // Min-heap: smaller frequency comes to top
        };
        priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> minHeap(cmp);

        for (const auto& [num, freq_count] : freq) {
            minHeap.push({freq_count, num});

            // Keep heap size exactly k
            if (minHeap.size() > k) {
                minHeap.pop();  // Remove least frequent
            }
        }

        // STEP 3: Extract result
        vector<int> result;
        while (!minHeap.empty()) {
            result.push_back(minHeap.top().second);
            minHeap.pop();
        }

        return result;
    }
};

/*
 * ALTERNATIVE APPROACH 3: BUCKET SORT (Linear Time)
 * ───────────────────────────────────────────────
 * For cases where frequency range is small:
 * 1. Count frequencies
 * 2. Create buckets: buckets[i] = list of elements with frequency i
 * 3. Iterate from highest frequency bucket, collect k elements
 * Time: O(n) — no comparison-based sort
 * Space: O(n) — buckets array of size n+1
 *
 * Better when: multiple queries or frequency range is limited.
 */

class SolutionBucketSort {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // Count frequencies
        unordered_map<int, int> freq;
        for (int num : nums) {
            freq[num]++;
        }

        // Create buckets: bucket[i] = elements with frequency i
        vector<vector<int>> buckets(nums.size() + 1);
        for (const auto& [num, freq_count] : freq) {
            buckets[freq_count].push_back(num);
        }

        // Collect top k from highest frequency buckets
        vector<int> result;
        for (int i = nums.size(); i >= 0 && result.size() < k; i--) {
            for (int num : buckets[i]) {
                result.push_back(num);
                if (result.size() == k) break;
            }
        }

        return result;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;
    SolutionBucketSort solBucket;

    // Test 1: Normal case
    {
        vector<int> nums = {1, 1, 1, 2, 2, 3};
        int k = 2;
        vector<int> result = sol.topKFrequent(nums, k);
        cout << "Test 1 (Min-Heap): ";
        for (int x : result) cout << x << " ";
        cout << "\n";
        // Expected: 1, 2 (in some order)

        result = solBucket.topKFrequent(nums, k);
        cout << "Test 1 (Bucket):   ";
        for (int x : result) cout << x << " ";
        cout << "\n";
    }

    // Test 2: k equals number of unique elements
    {
        vector<int> nums = {1};
        int k = 1;
        vector<int> result = sol.topKFrequent(nums, k);
        cout << "Test 2: ";
        for (int x : result) cout << x << " ";
        cout << "\n";
        // Expected: 1
    }

    // Test 3: All elements have same frequency
    {
        vector<int> nums = {4, 1, 1, -1, -3};
        int k = 2;
        vector<int> result = sol.topKFrequent(nums, k);
        cout << "Test 3 (Min-Heap): ";
        for (int x : result) cout << x << " ";
        cout << "\n";
        // Each element appears once, return any 2
    }

    // Test 4: Negative numbers
    {
        vector<int> nums = {-1, -1, -2};
        int k = 1;
        vector<int> result = sol.topKFrequent(nums, k);
        cout << "Test 4: ";
        for (int x : result) cout << x << " ";
        cout << "\n";
        // Expected: -1 (appears twice)
    }

    // Test 5: Larger dataset
    {
        vector<int> nums = {5, 1, 1, 1, 1, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4};
        int k = 3;
        vector<int> result = sol.topKFrequent(nums, k);
        cout << "Test 5 (Min-Heap): ";
        for (int x : result) cout << x << " ";
        cout << "\n";
        // Expected: 3 (5x), 4 (3x), 1 (4x) → {3, 1, 4} or similar
    }

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE (Min-Heap Approach)
 * ───────────────────────────────────────
 * Input: [1, 1, 1, 2, 2, 3], k = 2
 *
 * Step 1: Count frequencies
 * freq = {1: 3, 2: 2, 3: 1}
 *
 * Step 2: Build min-heap of size k
 * Iterate through freq map:
 *   1. (3, 1): heap.push({3, 1}) → heap: [(3, 1)]
 *   2. (2, 2): heap.push({2, 2}) → heap: [(2, 2), (3, 1)]
 *   3. (1, 3): heap.push({1, 3}) → heap size = 3 > k
 *              heap.pop() → remove (1, 3) (min)
 *              Result: [(2, 2), (3, 1)]
 *
 * Step 3: Extract result
 * result = [2, 1] (or [1, 2] depending on heap order)
 *
 * Note: Elements with frequencies [3, 2] are kept; [1] is removed ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Wrong heap comparator: Using max-heap instead of min-heap
 *    Would keep largest frequencies but remove them first when size exceeds k
 * 2. Off-by-one in heap size check: Should be > k, not >= k
 * 3. Assuming bucket sort is always faster: True only when max frequency << n
 * 4. Forgetting to handle k = unique elements count edge case
 * 5. Integer vs. pair comparisons: Comparator must compare frequencies, not elements
 *
 * When to use which:
 * - Min-heap: Default, good for most cases, O(n + m log k)
 * - Bucket sort: When frequency range is small or multiple queries, O(n)
 * - Full sort: When k is large relative to m (fewer savings)
 */
