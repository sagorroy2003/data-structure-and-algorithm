# Complexity Cheat Sheet

## Growth Order
- O(1) < O(log n) < O(n) < O(n log n) < O(n^2) < O(2^n)

## Practical Limits
- n <= 20: exponential sometimes acceptable
- n <= 1e3: O(n^2) may pass
- n <= 1e5: aim O(n log n) or O(n)
- n <= 1e6: prefer O(n)

## Common DS Costs
- unordered_map average lookup: O(1)
- map lookup: O(log n)
- heap push/pop: O(log n)
- sort: O(n log n)

## Memory Reminder
- int: 4 bytes
- long long: 8 bytes
- vector<int>(1e6): ~4 MB
