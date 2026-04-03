# 09_Sorting

## Concepts

### Definition
**Sorting** is the process of arranging elements in a specific order (ascending or descending). Sorting algorithms form the foundation for efficient data retrieval, searching, and problem-solving in computer science.

### Key Properties
- **In-place vs Extra Space**: Some algorithms (QuickSort, HeapSort) modify the original array; others (MergeSort, CountingSort) require O(n) extra space
- **Stable vs Unstable**: Stable sorts preserve relative order of equal elements; unstable may change it
- **Comparison-based vs Non-comparison**: Comparison-based (O(n log n) lower bound); non-comparison like radix sort can be O(n)
- **Adaptive**: Some algorithms benefit from partially sorted input (Insertion, Bubble)

### Sorting Complexity Budget
```
n ≤ 100K          → O(n log n) sorting (merge sort, heap sort, std::sort)
n ≤ 10K           → O(n²) acceptable (bubble, insertion for small n or nearly sorted)
n ≤ 1M            → O(n log n) required (radix sort or std::sort with optimization)
Radix Sort        → O(n*k) where k = number of digits/bytes
Counting Sort     → O(n + k) where k = range of input values
```

### Comparison Matrix
```
╔════════════════╦═════════╦═════════╦════════════╦═══════════╦═════════════╗
║ Algorithm      ║ Best    ║ Avg     ║ Worst      ║ Space     ║ Stable      ║
╠════════════════╬═════════╬═════════╬════════════╬═══════════╬═════════════╣
║ Bubble Sort    ║ O(n)    ║ O(n²)   ║ O(n²)      ║ O(1)      ║ YES         ║
║ Insertion      ║ O(n)    ║ O(n²)   ║ O(n²)      ║ O(1)      ║ YES         ║
║ Selection      ║ O(n²)   ║ O(n²)   ║ O(n²)      ║ O(1)      ║ NO          ║
║ Merge Sort     ║ O(n log n) ║ O(n log n) ║ O(n log n) ║ O(n)  ║ YES         ║
║ Quick Sort     ║ O(n log n) ║ O(n log n) ║ O(n²)      ║ O(log n) ║ NO         ║
║ Heap Sort      ║ O(n log n) ║ O(n log n) ║ O(n log n) ║ O(1)  ║ NO         ║
║ Counting Sort  ║ O(n+k)  ║ O(n+k)  ║ O(n+k)     ║ O(k)      ║ YES         ║
║ Radix Sort     ║ O(nk)   ║ O(nk)   ║ O(nk)      ║ O(n+k)    ║ YES         ║
║ std::sort      ║ O(n)    ║ O(n log n) ║ O(n log n) ║ O(log n) ║ NO (unstable_sort exists) ║
╚════════════════╩═════════╩═════════╩════════════╩═══════════╩═════════════╝
```

### When to Use What
- **Nearly Sorted Data**: Insertion Sort (O(n))
- **Small Arrays (n < 50)**: Insertion Sort for simplicity
- **General Purpose**: std::sort (introsort: quicksort + heapsort hybrid)
- **Stability Required**: std::stable_sort or MergeSort
- **Top K Elements**: Partial Sort or Heap
- **Small Range of Values**: Counting Sort or Radix Sort
- **Linked Lists**: MergeSort (no random access overhead)

### Common Patterns
1. **Custom Comparator**: Sort by derived property (e.g., Largest Number by concatenation)
2. **Counting Sort Pattern**: Count frequency, reconstruct (essential for duplicates)
3. **Partial Sort**: Find top K without fully sorting
4. **Two-Pass Sorting**: Sort by primary, then secondary key
5. **In-place Partition**: QuickSort's partition uses Lomuto or Hoare scheme

### STL Sorting Tools
```cpp
std::sort(arr.begin(), arr.end());                    // Default ascending
std::sort(arr.begin(), arr.end(), greater<int>());    // Descending
std::sort(v.begin(), v.end(), [](int a, int b) {      // Custom comparator
    return a > b;
});
std::stable_sort(arr.begin(), arr.end());             // Preserves equal element order
std::partial_sort(arr.begin(), arr.begin()+k, arr.end()); // Sort first k elements
std::nth_element(arr.begin(), arr.begin()+k, arr.end()); // Find kth smallest (linear time!)
```

### Complexity & Trade-Offs
- **QuickSort**: Fastest in practice (cache-friendly), O(n²) worst case on already sorted
- **MergeSort**: Guaranteed O(n log n), stable, but needs O(n) extra space
- **HeapSort**: In-place, guaranteed O(n log n), but not stable
- **std::sort**: Optimized introsort, hybrid of quicksort + insertion + heap, use by default
- **Radix Sort**: Linear time but only for integers/fixed-length strings

### Common Mistakes
1. **Assuming std::sort is stable** — use std::stable_sort if order matters
2. **Wrong comparator logic** — `a > b` for descending, not `a < b`
3. **Modifying container during iteration** — comparator must not have side effects
4. **Not considering space trade-off** — MergeSort is O(n) extra space
5. **Using comparison sort for integer ranges** — Radix Sort is O(n) for fixed-width ints
6. **Forgetting std::nth_element** — linear-time selection instead of partial_sort O(n log k)

### Interview Tips
1. **Start with std::sort** unless constraints force another algorithm
2. **Custom comparator mastery** — Largest Number, K Closest Points, etc.
3. **Know partition strategies** — Lomuto vs Hoare for QuickSort
4. **Recognize sort + greedy patterns** — Many greedy problems need pre-sorting
5. **Top K optimization** — Use heap (O(n log k)) instead of full sort (O(n log n))
6. **Stability requirement detection** — Detect when equal elements' order matters
7. **Space-time trade-off** — MergeSort (O(n) space) vs QuickSort (O(log n) space)
8. **Test edge cases**: empty array, single element, all equal, already sorted, reverse sorted, duplicates

### Interview Patterns by Difficulty
**Easy**: STL sort, stable_sort, custom comparator, partial_sort  
**Medium**: Top K using heap, merge k sorted arrays, sort with custom objects  
**Hard**: Merge intervals + sort, custom sort order with wildcards, median of stream
