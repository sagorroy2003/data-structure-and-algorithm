/*
 * PROBLEM   : Pow(x, n)
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/powx-n/
 * DIFFICULTY: Easy
 * PATTERN   : Recursion / Exponentiation by Squaring
 * TARGET    : Easy = 10–15 min | Medium = 20–25 min | Hard = 35–45 min
 *
 * PROBLEM STATEMENT (2–3 lines):
 * Compute x to the power of n, where x is a floating-point number and n is an
 * integer that may be negative. Handle overflow and precision carefully.
 *
 * CONSTRAINTS:
 * - -100.0 < x < 100.0
 * - -2^31 <= n <= 2^31 - 1
 *
 * EDGE CASES:
 * - n = 0 (always returns 1)
 * - n < 0 (return 1 / x^|n|)
 * - x = 0, n > 0
 * - x = 1 or x = -1
 */

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// APPROACH 1: BRUTE FORCE
// Idea    : Multiply x by itself n times.
// Time    : O(n)
// Space   : O(1)
// Why bad : Too slow for large n; does not handle negative n efficiently.
// ─────────────────────────────────────────────
/*
class Solution_Brute {
public:
    double myPow(double x, int n) {
        if (n < 0) {
            return 1.0 / myPow(x, -n);
        }
        double result = 1.0;
        for (int i = 0; i < n; ++i) {
            result *= x;
        }
        return result;
    }
};
*/

// ─────────────────────────────────────────────
// APPROACH 2: OPTIMIZED Fast Exponentiation by Squaring
// Idea    : Recursively compute pow(x, n/2) and square it. Handle odd powers.
// Time    : O(log n)
// Space   : O(log n) for recursion depth
// ─────────────────────────────────────────────
class Solution {
public:
    double myPow(double x, int n) {
        long long exponent = n;
        if (exponent < 0) {
            x = 1.0 / x;
            exponent = -exponent;
        }
        return powerHelper(x, exponent);
    }

private:
    double powerHelper(double x, long long n) {
        if (n == 0) {
            return 1.0;
        }

        double halfPower = powerHelper(x, n / 2);
        if (n % 2 == 0) {
            return halfPower * halfPower;
        } else {
            return halfPower * halfPower * x;
        }
    }
};

// ─────────────────────────────────────────────
// TEST CASES
// ─────────────────────────────────────────────
int main() {
    Solution sol;

    // Test 1: Normal case
    assert(abs(sol.myPow(2.0, 10) - 1024.0) < 1e-6);

    // Test 2: Negative exponent
    assert(abs(sol.myPow(2.0, -2) - 0.25) < 1e-6);

    // Test 3: Zero exponent
    assert(abs(sol.myPow(2.0, 0) - 1.0) < 1e-6);

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE:
 * Input : x = 2.0, n = 10
 * Step 1: powerHelper(2.0, 10)
 * Step 2: halfPower = powerHelper(2.0, 5)
 * Step 3: halfPower = powerHelper(2.0, 2) = 4.0, result = 4.0 * 4.0 * 2.0 = 32.0
 * Step 4: Return 32.0 * 32.0 = 1024.0
 * Output: 1024.0
 *
 * WHAT TO SAY IN INTERVIEW:
 * "I use the divide-and-conquer approach where exponentiation by squaring
 *  reduces the work to O(log n) by computing half the power and squaring it."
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
