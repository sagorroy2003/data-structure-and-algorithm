# 13_Graphs

## Concepts

### Definition
**Graphs** are data structures consisting of vertices (nodes) connected by edges. Graphs model real-world networks (social networks, maps, dependencies). Unlike trees, graphs can have cycles and multiple paths between nodes.

### Key Properties
- **Directed vs Undirected**: Edges have direction (digraph) or are bidirectional
- **Weighted vs Unweighted**: Edges carry costs (distances, weights) or uniform
- **Cyclic vs Acyclic**: DAG (Directed Acyclic Graph) has no cycles; useful for topological sort
- **Connected**: All vertices reachable from any vertex (undirected) or from designated source (directed)
- **Sparse vs Dense**: Few edges (adj list efficient) vs many edges (adj matrix efficient)

### Representation
```
Adjacency List (Sparse graphs, O(V+E) space):
  vector<vector<int>> adj;
  adj[u] contains all neighbors of u
  For weighted: vector<vector<pair<int,int>>> where pair=(neighbor, weight)

Adjacency Matrix (Dense graphs, O(V²) space):
  vector<vector<int>> matrix;
  matrix[u][v] = weight (or 1/0 for existence)
  Quick edge lookup O(1), but uses more space

Edge List:
  vector<pair<int,int>> edges; or vector<pair<pair<int,int>,int>> for weighted
  Useful for Kruskal's MST algorithm
```

### Traversal Methods
```
╔════════════╦══════════╦════════════╦════════════════╗
║ Traversal  ║ Time     ║ Space      ║ Use            ║
╠════════════╬══════════╬════════════╬════════════════╣
║ DFS        ║ O(V+E)   ║ O(V)       ║ Cycles, paths, components ║
║ BFS        ║ O(V+E)   ║ O(V)       ║ Shortest path (unweighted) ║
║ Topological║ O(V+E)   ║ O(V)       ║ Dependency ordering (DAG)  ║
║ Dijkstra's ║ O((V+E)logV) ║ O(V)   ║ Shortest path (weighted)   ║
║ Bellman-Ford║ O(VE)    ║ O(V)       ║ Shortest path (negative weights) ║
║ Floyd-Warshall║ O(V³)  ║ O(V²)      ║ All-pairs shortest paths   ║
║ Prim's MST ║ O((V+E)logV) ║ O(V)    ║ Min spanning tree (weighted) ║
║ Kruskal's MST║ O(E log E) ║ O(E)    ║ Min spanning tree with union-find ║
╚════════════╩══════════╩════════════╩════════════════╝
```

### Complexity Budget
```
n ≤ 100        → O(n³) all-pairs algorithms acceptable (Floyd-Warshall)
n ≤ 1K         → O(n²) matrix operations acceptable
n ≤ 10K        → O(n log n) or O(n + edges) required
n ≤ 100K+      → O(n) or O(n log n) linear/near-linear required
Edges ≈ V²     → Dense graph, use matrix representation
Edges << V²    → Sparse graph, use adjacency list
```

### Common Patterns
1. **DFS/BFS**: Explore all reachable vertices, detect connectivity
2. **Topological Sort**: Kahn's algorithm (BFS-based) or DFS-based, for DAGs
3. **Shortest Paths**:
   - Unweighted: BFS
   - Weighted non-negative: Dijkstra's (greedy)
   - General weighted: Bellman-Ford (can handle negative edges)
4. **Minimum Spanning Tree**: Prim's (greedy, O((V+E) log V)) or Kruskal's (O(E log E) with union-find)
5. **Union-Find (Disjoint Set Union)**: Efficient cycle detection, MST, connectivity queries
6. **Connected Components**: DFS/BFS from each unvisited vertex
7. **Bipartite Check**: 2-coloring via BFS/DFS

### STL and Graph Implementation
```cpp
// Adjacency list (most common for competitive programming)
vector<vector<int>> adj(n);

// Add edge: undirected
adj[u].push_back(v);
adj[v].push_back(u);

// Add edge: directed, weighted
vector<vector<pair<int,int>>> adj(n);
adj[u].push_back({v, weight});

// DFS (iterative with stack)
void dfs(int start, vector<vector<int>>& adj) {
    stack<int> st;
    vector<bool> visited(adj.size(), false);
    st.push(start);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (visited[u]) continue;
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) st.push(v);
        }
    }
}

// BFS (with queue)
void bfs(int start, vector<vector<int>>& adj) {
    queue<int> q;
    vector<bool> visited(adj.size(), false);
    q.push(start);
    visited[start] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}
```

### Common Mistakes
1. **Wrong graph representation**: Forgetting to add edges bidirectionally for undirected graphs
2. **Visited tracking**: Not marking visited nodes, causing infinite loops or revisits
3. **Off-by-one**: Vertex indices 0-based vs 1-based confusion
4. **Disconnected components**: Forgetting to run DFS/BFS from all unvisited vertices
5. **Topological sort on cyclic graph**: Algorithm assumes DAG; fails with cycles
6. **Dijkstra's with negative edges**: Algorithm fails; use Bellman-Ford instead
7. **Not resetting visited arrays**: Running multiple queries on same graph
8. **Self-loops and multiple edges**: Problem context determines if allowed

### Interview Tips
1. **Choose representation wisely**: Adjacency list for sparse, matrix for dense
2. **DFS vs BFS**: DFS for paths/cycles, BFS for shortest paths (unweighted)
3. **Topological sort mastery**: Essential for dependency/scheduling problems
4. **Shortest path selection**:
   - No weights → BFS
   - Positive weights → Dijkstra's
   - Negative weights allowed → Bellman-Ford
5. **MST patterns**: Prim's for random starting vertex, Kruskal's integrates well with union-find
6. **Union-Find optimization**: Path compression + union by rank → near O(1) amortized
7. **Bipartite detection**: 2-coloring check for matching problems
8. **Edge cases**: Single vertex, disconnected components, self-loops, multiple edges

### Interview Patterns by Difficulty
**Easy**: Adjacent nodes, connected components, path existence, 2-coloring  
**Medium**: Topological sort, shortest paths (Dijkstra), MST, cycle detection  
**Hard**: Network flow variations, all-pairs shortest paths, complex MST scenarios
