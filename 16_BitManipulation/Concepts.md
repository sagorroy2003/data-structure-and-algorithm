# 16_BitManipulation

## Concepts

### Definition
**Bit Manipulation** operates on numbers at the bit level using bitwise operators. Useful for:
- Solving problems involving binary representations
- Optimizing space and time (bit flags, compact storage)
- Implementing efficient algorithms (counting bits, power checking, XOR tricks)
- Integer-based problems requiring bit-level inspection

### Key Operators (C++)
```
Operator   Meaning              Example
──────────────────────────────────────────────
&          AND (both 1)         5 & 3 = 0b0101 & 0b0011 = 0b0001 = 1
|          OR (any 1)           5 | 3 = 0b0101 | 0b0011 = 0b0111 = 7
^          XOR (different)      5 ^ 3 = 0b0101 ^ 0b0011 = 0b0110 = 6
~          NOT (flip all)       ~5 = ...0b11111010 (sign-extended)
<<         Left shift (×2^k)    5 << 1 = 10
>>         Right shift (/2^k)   5 >> 1 = 2
```

### Common Bit Tricks
```
Trick                              Method
────────────────────────────────────────────────────────
Check if power of 2               (n & (n-1)) == 0 && n != 0
Count 1s in binary                __builtin_popcount(n)
Get rightmost 1 bit              n & -n (two's complement)
Toggle bit at position k          n ^= (1 << k)
Set bit at position k to 1        n |= (1 << k)
Clear bit at position k           n &= ~(1 << k)
Check bit at position k           (n >> k) & 1 or n & (1 << k)
Clear rightmost 1 bit            n &= (n-1)
XOR of 1 to n                     Pattern: n % 4 → {n, 1, n+1, 0}
Find missing single number        XOR all (pairs cancel, single remains)
Find two missing numbers          Space XOR, then partition by bit
```

### XOR Properties (Gold!)
```
Property                          Proof
────────────────────────────────────────────────
a ^ a = 0                         Same bit → different = 0
a ^ 0 = a                         Zero is identity
a ^ b = b ^ a                     Commutative
(a ^ b) ^ c = a ^ (b ^ c)        Associative
a ^ b ^ a = b                     Can rearrange, pairs cancel
```

### Complexity Budget
```
n ≤ 10^6          → O(n) bit counting OK
n ≤ 10^9          → O(32) bit-by-bit checks OK (32 bits for 32-bit int)
Bit DP            → O(n × 32) or O(n × 20) for digit DP
```

### Common Patterns
```
Pattern                  Problem Family              Key Insight
────────────────────────────────────────────────────────────────────
XOR cancellation        Single number, find missing  Pairs cancel via a ^ a = 0
Bit masking             Subset enumeration           1 << i represents inclusion
Power of 2 checks       Efficient checking           n & (n-1) trick
Rightmost bit isolation Finding unique bit sets      n & -n isolates rightmost 1
Bit DP / Digit DP       Constrained counting         Process bits left to right
Bitmask DP              State compression            ~2^20 states per dimension
Brian Kernighan         Count 1s optimally           Clear rightmost 1 in loop
Gray code               Minimize Hamming distance    Reflected binary code
```

### When to Use Bit Manipulation
1. **Explicit requirement**: "Count bits", "Power of 2", "Single number"
2. **Space optimization**: Tight constraints → use bitmasks for sets
3. **XOR advantage**: Pairs cancel → finding missing/unique elements
4. **Performance**: Bitwise operations faster than arithmetic (rarely bottleneck in interviews)
5. **Mathematical insight**: Some problems are naturally bit-based (e.g., nth gray code)

### Common Mistakes
1. **Forgetting n != 0** in power-of-2 check: 0 & (0-1) = 0, but 0 is NOT power of 2
2. **Integer overflow**: 1 << 31 undefined in signed char, use 1LL << 32 for 64-bit
3. **Sign extension in right shift**: >> on negative numbers pads with 1s (arith shift)
4. **Operator precedence**: & has lower precedence than != ; use parentheses!
5. **Not handling negative numbers**: Two's complement representation nuances
6. **Xor vs Or confusion**: XOR = "different", OR = "any"; easy mix-up
7. **Off-by-one in position**: Bit positions 0-indexed; position k has value 1 << k

### Interview Tips
1. **Think in binary**: Visualize examples in binary (0b prefix in code)
2. **Use built-ins**: __builtin_popcount, __builtin_clz, __builtin_ctz for speed
3. **Prove XOR correctness**: "Pairs cancel via XOR"; easy to explain
4. **Ask about constraints**: Is input guaranteed positive? Single int or long?
5. **Draw bit representations**: Helps clarify logic for interviewer
6. **Know Andrew Ng's trick**: XOR sum from 1 to n cycles every 4 values
7. **Gray code insight**: Nth gray code = N ^ (N >> 1); elegant!
8. **Fallback to brute if stuck**: Sometimes simpler to simulate bit by bit

### Interview Patterns by Difficulty
**Easy**: Power of 2, single number, count 1s, hamming weight  
**Medium**: Missing number, XOR variants, bit DP intro, gray code  
**Hard**: Bitmask DP (TSP), single number III, max XOR in array (trie-based)
