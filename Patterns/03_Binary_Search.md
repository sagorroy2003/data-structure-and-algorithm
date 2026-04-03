# Binary Search

## When to Use
- Sorted data lookup
- Monotonic predicate over answer space

## Index Search Template
```cpp
int l = 0, r = n - 1;
while (l <= r) {
    int m = l + (r - l) / 2;
    if (a[m] == target) return m;
    if (a[m] < target) l = m + 1;
    else r = m - 1;
}
return -1;
```

## Answer Search Template
```cpp
while (low < high) {
    long long mid = low + (high - low) / 2;
    if (feasible(mid)) high = mid;
    else low = mid + 1;
}
```

## Classic Problems
- First/last occurrence
- Search in rotated array
- Min eating speed / ship capacity / split array largest sum

## Pitfalls
- Overflow in midpoint
- Wrong boundary update causing infinite loop
- Unproven monotonic predicate
