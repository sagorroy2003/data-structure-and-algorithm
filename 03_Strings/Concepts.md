# Strings

## Definition
A string is an ordered sequence of characters, usually stored as a contiguous array of bytes or characters. In C++, `std::string` provides dynamic storage and rich utility operations.

## Key Properties
- Characters are accessed by index in constant time.
- Strings are often immutable in interview logic, even though `std::string` is mutable.
- Many string problems reduce to hashing, two pointers, sliding window, or dynamic programming.
- Lexicographic comparison is based on character order.
- Substring operations can cost linear time in the length of the slice.

## Internal Structure (ASCII Diagram)
Index:   [0]  [1]  [2]  [3]  [4]  [5]
Chars:   [c]  [o]  [d]  [e]  [r]  [s]
          |-----------------------|
          contiguous character buffer

## Time & Space Complexity Table
| Operation              | Best | Average | Worst | Space |
|-----------------------|------|---------|-------|-------|
| Access by index       | O(1) | O(1)    | O(1)  | O(1)  |
| Search for char       | O(1) | O(n)    | O(n)  | O(1)  |
| Append                | O(1) | O(1)    | O(n)  | O(1)  |
| Insert in middle      | O(n) | O(n)    | O(n)  | O(1)  |
| Delete in middle      | O(n) | O(n)    | O(n)  | O(1)  |
| Compare two strings   | O(1) | O(n)    | O(n)  | O(1)  |

## Complexity Budget (Interview Decision Guide)
| Input Size (n)    | Max Allowed Complexity | Typical Algorithm         |
|------------------|------------------------|---------------------------|
| n ≤ 10           | O(n!)                  | Permutations, brute force |
| n ≤ 20           | O(2^n)                 | Subsets, bitmask DP       |
| n ≤ 100          | O(n^3)                 | Floyd-Warshall, 3-sum     |
| n ≤ 1,000        | O(n^2)                 | DP on substrings          |
| n ≤ 100,000      | O(n log n)             | Sorting + scanning        |
| n ≤ 1,000,000    | O(n)                   | Hashing, sliding window   |
| n ≤ 10^8         | O(log n) or O(1)       | Binary search, math       |

## Common Patterns for This Topic
- Hashing / frequency counting
- Two pointers
- Sliding window
- Prefix hashing / rolling hash
- Stack-based parsing
- Trie / prefix tree
- Dynamic programming on substrings
- Backtracking for permutations / combinations

## Pattern Trigger Table
| If the problem says...                | Think...                    |
|--------------------------------------|-----------------------------|
| "rearrange letters"                 | Frequency count / HashMap   |
| "longest substring without repeat"   | Sliding window              |
| "palindrome"                        | Two pointers / DP           |
| "prefix match"                      | Trie / sorting              |
| "edit one string into another"      | Dynamic programming         |
| "balanced parentheses"              | Stack                       |

## STL Tools for This Topic (C++ Specific)
- string s = "hello"            → dynamic string
- s.size() / s.length()          → number of characters
- s.substr(pos, len)             → substring copy
- s.find("abc")                 → locate substring
- sort(s.begin(), s.end())       → sort characters
- reverse(s.begin(), s.end())    → reverse string
- unordered_map<char, int> cnt   → frequency table
- accumulate(...)                → sum helper when using numeric strings

## Key Formulas / Math
- Character frequency difference: countA[c] - countB[c]
- Prefix hash idea: hash[i] = hash of s[0..i]
- Sliding window invariant: maintain valid character counts within [l, r]
- Edit distance transition: min(insert, delete, replace) + 1

## Common Mistakes
- Forgetting that substrings may allocate and copy.
- Mixing up signed `char` with array indices.
- Using `int` when the problem requires `long long` for rolling hashes.
- Not shrinking the window enough in substring problems.
- Treating case-insensitive and case-sensitive problems the same.

## Interview Tips
- Clarify whether spaces, punctuation, and case matter.
- State whether you are counting characters or comparing full substrings.
- Mention if you can solve in one pass with a window or need DP.
- For string anagram-style problems, talk about frequency invariants first.
