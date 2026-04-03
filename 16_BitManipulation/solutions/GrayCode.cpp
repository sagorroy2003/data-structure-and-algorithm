/*
 * PROBLEM   : Gray Code
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/gray-code/
 * DIFFICULTY: Medium
 * PATTERN   : Bit Reflection / Reflected Binary Code
 * TARGET    : 21 minutes
 *
 * The gray code is a binary numeral system where two successive values
 * differ in only one bit. Given an integer n, return the sequence of n-bit
 * gray codes (0 to 2^n - 1).
 *
 * Example: n = 2
 * Gray codes: [0, 1, 3, 2] (binary: [00, 01, 11, 10])
 * Notice: each adjacent pair differs by exactly one bit.
 *
 * Example: n = 0
 * Gray codes: [0]
 *
 * Pattern for n=3: [0, 1, 3, 2, 6, 7, 5, 4] (binary: [000, 001, 011, 010, 110, 111, 101, 100])
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: XOR FORMULA (Elegant & Direct)
 * ────────────────────────────────────────────
 * Key insight: Gray code G(n) = n ^ (n >> 1)
 *
 * This formula directly converts binary number n to its Gray code.
 * Why? Shifting n right by 1 and XORing gives the bit reflection property.
 *
 * Example:
 *   n=0: G(0) = 0 ^ 0 = 0           (binary: 0)
 *   n=1: G(1) = 1 ^ 0 = 1           (binary: 1)
 *   n=2: G(2) = 2 ^ 1 = 0b10 ^ 0b01 = 0b11 = 3
 *   n=3: G(3) = 3 ^ 1 = 0b11 ^ 0b01 = 0b10 = 2
 *   n=4: G(4) = 4 ^ 2 = 0b100 ^ 0b010 = 0b110 = 6
 *   n=5: G(5) = 5 ^ 2 = 0b101 ^ 0b010 = 0b111 = 7
 *
 * Verify n=2: [G(0), G(1), G(2), G(3)] = [0, 1, 3, 2] ✓
 *
 * Time: O(2^n) — generating 2^n values
 * Space: O(2^n) — result array (not counting output)
 *
 * Why this works (Deep Dive):
 * Gray code is reflected binary. Each (n+1)-bit code is built from:
 * - First half: n-bit codes with 0 prefix
 * - Second half: n-bit codes (reversed) with 1 prefix
 * XOR with a shifted version captures this reflection!
 */

class Solution {
public:
    vector<int> grayCode(int n) {
        vector<int> result;

        for (int i = 0; i < (1 << n); i++) {  // 1 << n = 2^n
            result.push_back(i ^ (i >> 1));    // Gray code formula
        }

        return result;
    }
};

/*
 * APPROACH 2: REFLECTION (Recursive Intuition)
 * ──────────────────────────────────────────────
 * Build (n+1)-bit codes by reflecting (n)-bit codes:
 * 1. Start with n-bit gray codes
 * 2. Take them in reverse order
 * 3. Prepend 1 to each (set MSB)
 * Result: (n+1)-bit gray codes
 *
 * Example n=1: [0, 1]
 * Reverse: [1, 0]
 * Add MSB: [3, 2] (0b11, 0b10)
 * Result: [0, 1, 3, 2]
 *
 * Time: O(2^n) — still generate all codes
 * Space: O(1) excluding output
 *
 * More intuitive but slower in practice.
 */

class Solution2 {
public:
    vector<int> grayCode(int n) {
        vector<int> result;
        result.push_back(0);

        for (int i = 0; i < n; i++) {
            int size = result.size();
            // Mirror and add MSB (1 << i)
            for (int j = size - 1; j >= 0; j--) {
                result.push_back(result[j] | (1 << i));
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

    // Test 1: n=2
    vector<int> result1 = sol.grayCode(2);
    cout << "Test 1: n=2: ";
    for (int x : result1) cout << x << " ";
    cout << "(expected: 0 1 3 2)\n";

    // Test 2: n=0
    vector<int> result2 = sol.grayCode(0);
    cout << "Test 2: n=0: ";
    for (int x : result2) cout << x << " ";
    cout << "(expected: 0)\n";

    // Test 3: n=1
    vector<int> result3 = sol.grayCode(1);
    cout << "Test 3: n=1: ";
    for (int x : result3) cout << x << " ";
    cout << "(expected: 0 1)\n";

    // Test 4: n=3
    vector<int> result4 = sol.grayCode(3);
    cout << "Test 4: n=3: ";
    for (int x : result4) cout << x << " ";
    cout << "(expected: 0 1 3 2 6 7 5 4)\n";

    // Verify adjacency (one-bit difference)
    cout << "\nVerifying adjacent pairs differ by 1 bit:\n";
    for (int i = 0; i < result4.size() - 1; i++) {
        int diff = result4[i] ^ result4[i + 1];
        int bitCount = __builtin_popcount(diff);
        cout << "  " << result4[i] << " vs " << result4[i + 1] << ": "
             << bitCount << " bit(s) differ\n";
    }

    return 0;
}

/*
 * WALKTHROUGH EXAMPLE
 * ───────────────────
 * Input: n = 2
 *
 * Generate 2^2 = 4 values (i from 0 to 3)
 *
 * i=0: G(0) = 0 ^ (0 >> 1) = 0 ^ 0 = 0
 * i=1: G(1) = 1 ^ (1 >> 1) = 1 ^ 0 = 1
 * i=2: G(2) = 2 ^ (2 >> 1) = 0b10 ^ 0b01 = 0b11 = 3
 * i=3: G(3) = 3 ^ (3 >> 1) = 0b11 ^ 0b01 = 0b10 = 2
 *
 * Result: [0, 1, 3, 2]
 *
 * Verify adjacency:
 *   0 (0b00) vs 1 (0b01): XOR = 0b01, popcount = 1 ✓
 *   1 (0b01) vs 3 (0b11): XOR = 0b10, popcount = 1 ✓
 *   3 (0b11) vs 2 (0b10): XOR = 0b01, popcount = 1 ✓
 *
 * FAILURE ANALYSIS
 * ────────────────
 * 1. Forgetting the shift:
 *    Using just n instead of n ^ (n >> 1); produces binary sequence, not Gray
 * 2. Wrong shift direction:
 *    Using n << 1 instead of n >> 1; breaks the formula
 * 3. Loop bound:
 *    Using 2^n incorrectly (e.g., n instead of 1 << n); misses values
 * 4. Off-by-one:
 *    Iterating 0 to 2^n-1 vs 0 to 2^n; latter has one extra
 * 5. Not verifying adjacency:
 *    Forgetting to check that consecutive codes differ by one bit
 *
 * Key insight: Gray code = n ^ (n >> 1) is elegant!
 * Bit reflection naturally minimizes changes between consecutive codes.
 */
