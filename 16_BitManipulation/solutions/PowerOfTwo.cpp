/*
 * PROBLEM   : Power of Two
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/power-of-two/
 * DIFFICULTY: Easy
 * PATTERN   : Bit Trick
 * TARGET    : 10 minutes
 *
 * Given an integer n, return true if n is a power of two, false otherwise.
 *
 * A power of two is a number 2^k for some non-negative integer k.
 * Examples: 1 (2^0), 2 (2^1), 4 (2^2), 8 (2^3), 16 (2^4), ...
 *
 * Example: n = 16
 * 16 = 2^4, so return true
 *
 * Example: n = 3
 * 3 is not a power of two, so return false
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: BRUTE FORCE (Loop Division)
 * ────────────────────────────────────────
 * Repeatedly divide n by 2. If we reach 1, it's a power of 2.
 * If we get remainder 1 and n > 2, not a power of 2.
 *
 * Time: O(log n) — at most 32-64 divisions for 32/64-bit int
 * Space: O(1)
 *
 * Works but not optimal.
 */

/*
 * APPROACH 2: BIT TRICK (Optimal)
 * ────────────────────────────────
 * Key insight: Power of 2 in binary has exactly ONE '1' bit.
 * Examples:
 *   1 = 0b1
 *   2 = 0b10
 *   4 = 0b100
 *   8 = 0b1000
 *   3 = 0b11 (NOT power of 2)
 *   5 = 0b101 (NOT power of 2)
 *
 * Magic trick: n & (n-1) clears the rightmost '1' bit.
 * For power of 2, this results in 0.
 *
 * Why: If n = 0b...1000 (one '1'), then n-1 = 0b...0111 (zeros become ones below)
 * n & (n-1) = 0b...1000 & 0b...0111 = 0
 *
 * Example:
 *   n = 8   = 0b1000
 *   n-1 = 7 = 0b0111
 *   8 & 7   = 0b0000 = 0 ✓
 *
 *   n = 6   = 0b0110
 *   n-1 = 5 = 0b0101
 *   6 & 5   = 0b0100 = 4 ≠ 0 ✓
 *
 * Must check n > 0: 0 & -1 = 0, but 0 is NOT a power of 2!
 *
 * Time: O(1) — single bitwise operation
 * Space: O(1)
 */

class Solution {
public:
    bool isPowerOfTwo(int n) {
        // Must be positive, and n & (n-1) must be 0
        return n > 0 && (n & (n - 1)) == 0;
    }
};

/*
 * ALTERNATIVE: Using __builtin_popcount
 * ──────────────────────────────────────
 * Count number of 1 bits. If exactly 1, it's a power of 2.
 * Time: O(1) (built-in typically fast)
 * Less elegant but also works.
 */
class Solution2 {
public:
    bool isPowerOfTwo(int n) {
        return n > 0 && __builtin_popcount(n) == 1;
    }
};

/*
 * TEST CASES
 */
int main() {
    Solution sol;

    // Test 1: Example true
    cout << "Test 1: n=16: " << (sol.isPowerOfTwo(16) ? "true" : "false") << " (expected true)\n";

    // Test 2: Example false
    cout << "Test 2: n=3: " << (sol.isPowerOfTwo(3) ? "true" : "false") << " (expected false)\n";

    // Test 3: n=1 (2^0)
    cout << "Test 3: n=1: " << (sol.isPowerOfTwo(1) ? "true" : "false") << " (expected true)\n";

    // Test 4: n=0 (edge case, not power of 2)
    cout << "Test 4: n=0: " << (sol.isPowerOfTwo(0) ? "true" : "false") << " (expected false)\n";

    // Test 5: n=2 (smallest power of 2 > 1)
    cout << "Test 5: n=2: " << (sol.isPowerOfTwo(2) ? "true" : "false") << " (expected true)\n";

    // Test 6: Negative
    cout << "Test 6: n=-16: " << (sol.isPowerOfTwo(-16) ? "true" : "false") << " (expected false)\n";

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: n = 16
 *
 * Check 1: n > 0? 16 > 0? YES
 *
 * Check 2: n & (n-1) == 0?
 * n    = 16 = 0b10000
 * n-1  = 15 = 0b01111
 * 16 & 15 = 0b10000 & 0b01111 = 0b00000 = 0 ✓
 *
 * Both checks pass → return true ✓
 *
 * Input: n = 3
 *
 * Check 1: n > 0? 3 > 0? YES
 *
 * Check 2: n & (n-1) == 0?
 * n    = 3 = 0b11
 * n-1  = 2 = 0b10
 * 3 & 2 = 0b11 & 0b10 = 0b10 = 2 ≠ 0 ✗
 *
 * Second check fails → return false ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Forgetting n > 0 check:
 *    0 & -1 = 0 (true), so returns true, but 0 is NOT power of 2
 * 2. Using XOR instead of AND:
 *    n ^ (n-1) doesn't have same property; wrong result
 * 3. Off-by-one with n-1:
 *    Using n+1 or n-2 instead; breaks the bit logic
 * 4. Only checking n > 0:
 *    Forgetting the AND check; accepts non-powers like 6
 * 5. Confusing with other bit tricks:
 *    Using n & 1 (checks if odd); not relevant here
 *
 * Key insight: n & (n-1) removes rightmost 1 bit.
 * For power of 2 (exactly one 1 bit), result is 0!
 */
