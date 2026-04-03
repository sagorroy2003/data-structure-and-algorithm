# Binary Search Recipes

## First True Pattern
```cpp
long long lo = L, hi = R;
while (lo < hi) {
    long long mid = lo + (hi - lo) / 2;
    if (ok(mid)) hi = mid;
    else lo = mid + 1;
}
return lo;
```

## Last True Pattern
```cpp
long long lo = L, hi = R;
while (lo < hi) {
    long long mid = lo + (hi - lo + 1) / 2;
    if (ok(mid)) lo = mid;
    else hi = mid - 1;
}
return lo;
```

## Checklist
- Prove monotonic predicate
- Define search boundaries carefully
- Use long long for bounds/mid
