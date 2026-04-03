/*
 * PROBLEM   : Largest Rectangle in Histogram
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/largest-rectangle-in-histogram/
 * DIFFICULTY: Hard
 * PATTERN   : Monotonic Stack
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Given bar heights in a histogram, compute the area of the largest rectangle
 * that can be formed using contiguous bars.
 *
 * CONSTRAINTS:
 * - 1 <= heights.size() <= 10^5
 * - 0 <= heights[i] <= 10^4
 *
 * EDGE CASES:
 * - Strictly increasing heights
 * - Strictly decreasing heights
 * - All equal heights
 * - Single bar
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : For every bar, expand left and right to find its maximal width.
// Time    : O(n^2)
// Space   : O(1)
// Why bad : Too slow for large histograms.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    int largestRectangleArea(vector<int>& heights) {
        int bestArea = 0;
        for (int index = 0; index < (int)heights.size(); ++index) {
            int left = index;
            int right = index;
            while (left > 0 && heights[left - 1] >= heights[index]) {
                --left;
            }
            while (right + 1 < (int)heights.size() && heights[right + 1] >= heights[index]) {
                ++right;
            }
            bestArea = max(bestArea, heights[index] * (right - left + 1));
        }
        return bestArea;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Monotonic Stack
// Idea    : Maintain indices of increasing heights. When a shorter bar appears,
//           compute areas with bars that can no longer extend rightward.
// Time    : O(n)
// Space   : O(n)
// ─────────────────────────────────────────────
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        stack<int> increasingIndices;
        int bestArea = 0;

        for (int index = 0; index <= (int)heights.size(); ++index) {
            int currentHeight = (index == (int)heights.size()) ? 0 : heights[index];

            while (!increasingIndices.empty() && currentHeight < heights[increasingIndices.top()]) {
                int height = heights[increasingIndices.top()];
                increasingIndices.pop();

                int leftBoundary = increasingIndices.empty() ? -1 : increasingIndices.top();
                int width = index - leftBoundary - 1;
                bestArea = max(bestArea, height * width);
            }

            increasingIndices.push(index);
        }

        return bestArea;
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    vector<int> heights1 = {2, 1, 5, 6, 2, 3};
    assert(sol.largestRectangleArea(heights1) == 10);

    // Test 2: Single bar
    vector<int> heights2 = {4};
    assert(sol.largestRectangleArea(heights2) == 4);

    // Test 3: Increasing heights
    vector<int> heights3 = {1, 2, 3, 4, 5};
    assert(sol.largestRectangleArea(heights3) == 9);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : [2, 1, 5, 6, 2, 3]
 * Step 1: Keep indices of increasing heights on the stack.
 * Step 2: When height 2 appears after 6, pop bars that cannot extend further.
 * Step 3: Compute rectangle width using the new top as the left boundary.
 * Step 4: Track the maximum area across all pops.
 * Output: 10
 *
 * WHAT TO SAY IN INTERVIEW:
 * "The monotonic stack stores bars in increasing height order. When a shorter
 *  bar arrives, I know the popped bar's rectangle has found its right boundary,
 *  so I can compute its full area immediately."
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
