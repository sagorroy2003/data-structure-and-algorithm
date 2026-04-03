# Prefix Sum

## When to Use
- Repeated range sum queries
- Subarray sum/count equals target

## 1D Prefix
```cpp
vector<long long> pre(n + 1, 0);
for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
// sum [l, r] = pre[r + 1] - pre[l]
```

## Prefix + Hash Map
- Track first seen prefix for longest length
- Track frequency of prefix for count of subarrays

## Classic Problems
- Subarray Sum Equals K
- Range Sum Query
- Contiguous Array

## Pitfalls
- Mixing inclusive/exclusive ranges
- Using int instead of long long
- Forgetting initial prefix 0 in map
