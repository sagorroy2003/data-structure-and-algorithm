# 12_Heaps (Priority Queues)

## Concepts

### Definition
**Heap** is a specialized tree-based data structure that satisfies the heap property: every parent node is ordered relative to its children. Used to efficiently retrieve the minimum (min-heap) or maximum (max-heap) element in O(1), and insert/delete in O(log n).

### Key Properties
- **Complete Binary Tree**: All levels filled except possibly the last (filled left-to-right)
- **Array Representation**: For node at index i:
  - Left child: index 2i+1
  - Right child: index 2i+2
  - Parent: index (i-1)/2
- **Heap Property**:
  - Min-Heap: parent ≤ children (root is minimum)
  - Max-Heap: parent ≥ children (root is maximum)
- **NOT a BST**: No left vs right ordering, only parent-child constraints

### Heap Operations
```
╔═════════════╦═════════╦═════════════════════════════╗
║ Operation   ║ Time    ║ Description                 ║
╠═════════════╬═════════╬═════════════════════════════╣
║ Insert      ║ O(log n)║ Add to end, bubble up       ║
║ Extract Min ║ O(log n)║ Remove root, move last to root, bubble down ║
║ Peek Min    ║ O(1)    ║ Return root (no removal)    ║
║ Heapify     ║ O(n)    ║ Build heap from array       ║
║ Delete      ║ O(log n)║ Find, swap with last, remove, reheapify ║
║ Merge       ║ O(n)    ║ Concatenate and heapify     ║
╚═════════════╩═════════╩═════════════════════════════╝
```

### Complexity Budget
```
n ≤ 100K       → O(n log n) heap operations (sorting/merging)
Top k elements → Use min-heap of size k: O(n log k) vs O(n log n)
Streaming data → Maintain heap for median/percentiles
k ≤ 10         → Binary or linear search on heap may be faster than heap ops
```

### Heap Use Cases
1. **Heap Sort**: Build heap in O(n), extract min n times = O(n log n)
2. **Priority Queue**: Task scheduling, Dijkstra's algorithm, Prim's MST
3. **Top K Elements**: Min-heap of size k maintains k largest; max-heap for k smallest
4. **Median Maintenance**: Two heaps (max-heap of small, min-heap of large)
5. **Merge K Sorted Lists**: Min-heap of one element from each list
6. **Stream Processing**: Maintain heap as data arrives

### STL Heap Tools
```cpp
vector<int> heap;
int n = 10;

// Buildheap in-place from array (linear time)
make_heap(heap.begin(), heap.end());                  // Max-heap by default
make_heap(heap.begin(), heap.end(), greater<int>()); // Min-heap

// Push: add to end then bubble up
heap.push_back(5);
push_heap(heap.begin(), heap.end());                  // O(log n)

// Pop: remove top, move last to root, bubble down
pop_heap(heap.begin(), heap.end());                   // O(log n)
heap.pop_back();                                      // Actual removal

// Priority queue (wrapper around heap)
priority_queue<int> maxHeap;                          // Max-heap
priority_queue<int, vector<int>, greater<int>> minHeap; // Min-heap
maxHeap.push(5);
maxHeap.top();    // O(1)
maxHeap.pop();    // O(log n)
```

### Common Mistakes
1. **Confusing heap order**: Max-heap has largest at root; min-heap has smallest
2. **Forgetting to pop after extracting**: Using top() leaves element in heap
3. **Using vector without heap operations**: Direct access to vector doesn't maintain heap property
4. **Wrong comparator**: `greater<int>()` makes min-heap in priority_queue
5. **Boundary conditions**: Off-by-one in parent/child index calculations
6. **Not maintaining heap size for K problems**: Heap should stay size ≤ k
7. **Assuming sorted output**: Heap-extracted elements are NOT fully sorted (only heap-ordered)

### Interview Tips
1. **Recognize top K patterns**: Min-heap of size k is optimal (O(n log k) vs O(n log n))
2. **Two-heap median trick**: Max-heap for left half, min-heap for right half
3. **Heap vs sort trade-off**: If k << n, use heap; if k ≈ n, sort might be faster
4. **Priority queue in graphs**: Essential for Dijkstra's, Prim's MST
5. **Lazy deletion trick**: Mark for deletion in heap, skip during extraction
6. **Custom comparators**: Define for objects/pairs; comparison function is critical
7. **When order doesn't matter**: If only need top k, heap suffices; if need sorted top k, sort after
8. **Edge cases**: Empty heap, single element, tied values (stability depends on problem)

### Interview Patterns by Difficulty
**Easy**: Max/min element, K largest/smallest, last stone game  
**Medium**: Kth largest, median of stream, merge k sorted lists, reorganize string  
**Hard**: Sliding window median, IPO scheduling, trapping rainwater variant

### Heap vs Other Data Structures
```
Structure          | Min/Max | Insert | Delete | Sorted Traversal
─────────────────────────────────────────────────────────────────
Array              | O(n)    | O(1)   | O(n)   | O(n log n)
BST                | O(h)    | O(h)   | O(h)   | O(n)
Balanced BST       | O(log n)| O(log n)| O(log n)| O(n)
Heap               | O(1)    | O(log n)| O(log n)| O(n log n)
Hash Table         | O(n)    | O(1)   | O(1)   | O(n)
─────────────────────────────────────────────────────────────────
Choose heap for:
- Top K queries (K < N/2)
- Priority-based processing
- Stream aggregation (median, percentiles)
```
