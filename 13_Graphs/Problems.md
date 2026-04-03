# 13_Graphs — Problems

## EASY (10–15 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Number of Islands | Easy | LeetCode | DFS/BFS + Island Counting | [LeetCode 200](https://leetcode.com/problems/number-of-islands/) | 12 min | ☐ |
| 2 | Friend Circles | Easy | LeetCode | Union-Find / DFS Components | [LeetCode 547](https://leetcode.com/problems/friend-circles/) | 11 min | ☐ |
| 3 | Validate Binary Search Tree Path | Easy | LeetCode | Graph Path Validation | [LeetCode 257](https://leetcode.com/problems/binary-tree-paths/) | 10 min | ☐ |
| 4 | Clone Graph | Easy | LeetCode | DFS/BFS Graph Cloning | [LeetCode 133](https://leetcode.com/problems/clone-graph/) | 14 min | ☐ |
| 5 | Is Graph Bipartite | Easy | LeetCode | 2-Coloring / BFS | [LeetCode 785](https://leetcode.com/problems/is-graph-bipartite/) | 13 min | ☐ |

## MEDIUM (20–25 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Course Schedule | Medium | LeetCode | Topological Sort / Cycle Detection | [LeetCode 207](https://leetcode.com/problems/course-schedule/) | 21 min | ☐ |
| 2 | Network Delay Time | Medium | LeetCode | Dijkstra's Shortest Path | [LeetCode 743](https://leetcode.com/problems/network-delay-time/) | 23 min | ☐ |
| 3 | Number of Connected Components | Medium | LeetCode | Union-Find / DFS | [LeetCode 323](https://leetcode.com/problems/number-of-connected-components-in-an-undirected-graph/) | 20 min | ☐ |
| 4 | Minimum Height Trees | Medium | LeetCode | Topological Sort / Layer-by-layer | [LeetCode 310](https://leetcode.com/problems/minimum-height-trees/) | 24 min | ☐ |
| 5 | Word Ladder | Medium | LeetCode | BFS Shortest Path in Graph | [LeetCode 127](https://leetcode.com/problems/word-ladder/) | 22 min | ☐ |

## HARD (35–45 min target)

| # | Problem | Difficulty | Platform | Pattern | Link | ⏱ | ✓ |
|---|---------|-----------|----------|---------|------|---|---|
| 1 | Reconstruct Flights Itinerary | Hard | LeetCode | Eulerian Path / Hierholzer | [LeetCode 332](https://leetcode.com/problems/reconstruct-itinerary/) | 38 min | ☐ |
| 2 | Alien Dictionary | Hard | LeetCode | Topological Sort + Graph Build | [LeetCode 269](https://leetcode.com/problems/alien-dictionary/) | 40 min | ☐ |
| 3 | Minimum Spanning Tree / Kruskal | Hard | LeetCode | Kruskal's MST + Union-Find | [LeetCode 1584](https://leetcode.com/problems/min-cost-to-connect-all-points/) | 42 min | ☐ |

---

## Notes
- **DFS vs BFS**: DFS for connected components/paths, BFS for shortest paths (unweighted)
- **Topological Sort**: Use Kahn's algorithm (BFS) for cycle detection, DFS for reconstruction
- **Dijkstra's Algorithm**: Greedy shortest path for non-negative weights; fails on negative weights
- **Union-Find**: Essential for cycle detection and MST; use path compression + union by rank
- **Graph Representation**: Adjacency list for sparse graphs (interview standard)
