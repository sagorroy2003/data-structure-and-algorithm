# Graph

## Core Models
- Directed / undirected
- Weighted / unweighted
- DAG / cyclic

## Key Algorithms
- BFS: shortest path in unweighted graph
- DFS: traversal, cycle detection, components
- Topological sort: DAG ordering
- Dijkstra: shortest path with non-negative weights
- Union-Find: connectivity queries

## Complexity Cheats
- BFS/DFS: O(V + E)
- Dijkstra (heap): O((V + E) log V)
- Kahn topological sort: O(V + E)

## Classic Problems
- Number of Islands
- Course Schedule
- Network Delay Time

## Pitfalls
- Wrong edge direction
- Missing visited checks
- Reusing queue/state across test cases
