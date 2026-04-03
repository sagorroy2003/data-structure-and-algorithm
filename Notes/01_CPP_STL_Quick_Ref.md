# C++ STL Quick Reference

## Containers
- vector: dynamic array
- deque: double-ended queue
- list: doubly linked list
- stack / queue / priority_queue
- set / unordered_set
- map / unordered_map

## Useful Algorithms
- sort, stable_sort
- lower_bound, upper_bound
- binary_search
- reverse, unique
- next_permutation
- accumulate

## Priority Queue
```cpp
priority_queue<int> maxh;
priority_queue<int, vector<int>, greater<int>> minh;
```

## Fast I/O
```cpp
ios::sync_with_stdio(false);
cin.tie(nullptr);
```
