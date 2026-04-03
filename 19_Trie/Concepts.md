# 19_Trie

## Concepts

### Definition
A **Trie (Prefix Tree)** is a tree data structure for storing strings where each node represents a character, and paths from root to nodes represent prefixes.

It is ideal for:
- Prefix search
- Auto-complete
- Dictionary word lookup
- Fast string insert/search with shared prefixes

### Core Idea
Instead of comparing full strings repeatedly, Trie stores common prefixes once.

Example words: `cat`, `car`, `cart`
```
(root)
  |
  c
  |
  a
 / \
 t   r*
      \
       t*
```
`*` marks end of a valid word.

### Typical Operations
```
Operation               Time Complexity
---------------------------------------
Insert word             O(L)
Search full word        O(L)
StartsWith prefix       O(P)
Delete word             O(L) (with cleanup)
```
- `L` = word length
- `P` = prefix length

### Space Complexity
Worst-case: O(total characters across all inserted words).
If words share many prefixes, Trie is space-efficient relative to storing full copies.

### Node Structure (C++)
For lowercase English letters:
- `children[26]` pointers
- `isEnd` boolean

Alternative:
- `unordered_map<char, Node*> children` for larger character sets

### Common Trie Variants
```
Variant                 Use Case
-----------------------------------------------
Basic Trie              Insert, search, prefix check
Compressed Trie (Radix) Reduce memory / path compression
Ternary Search Tree     Memory-friendly alternative
Bitwise Trie            Max XOR / integer bit problems
Aho-Corasick Trie       Multiple pattern matching
```

### When Trie Is Better Than Hash Set
Use Trie when you need:
1. Prefix queries (`startsWith`) frequently
2. Lexicographic traversal
3. Auto-complete top-k suggestions
4. Efficient wildcard / dictionary matching with DFS

Use hash set when only exact lookup is needed.

### Common Patterns
```
Pattern                         Problem Family
---------------------------------------------------------------
Insert + exact search           Design Add/Search Words
Prefix filtering                StartsWith, autocomplete
Backtracking + Trie             Word Search II on grids
Bitwise trie                    Max XOR of two numbers
Trie + DFS                      Replace words, shortest root
```

### Common Mistakes
1. Forgetting `isEnd` check for full-word search
2. Treating prefix existence as word existence
3. Not freeing memory (manual pointer management)
4. Wrong character indexing (`c - 'a'` assumptions)
5. Missing null checks while traversing children
6. Incorrect handling of duplicate insertions
7. Overusing Trie for tiny inputs where hash set is simpler

### Interview Tips
1. Clarify character set (lowercase? uppercase? unicode?)
2. Mention complexity in terms of string length, not number of words
3. Explain why Trie beats hash set for prefix-heavy workloads
4. For Word Search II, prune with Trie to avoid useless DFS paths
5. Discuss memory tradeoffs (array vs hashmap children)
6. Use iterative insert/search for cleaner code
7. If asked advanced, mention compressed trie / Aho-Corasick

### Interview Patterns by Difficulty
**Easy**: Implement Trie, prefix lookup  
**Medium**: Replace words, wildcard dictionary, search suggestions  
**Hard**: Word Search II, stream checker, max XOR with bitwise trie
