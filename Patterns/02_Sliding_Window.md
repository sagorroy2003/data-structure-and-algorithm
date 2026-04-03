# Sliding Window

## When to Use
- Contiguous subarray/substring
- Ask for longest/shortest/count under constraint

## Fixed Window
```cpp
for (int i = 0; i < n; i++) {
    add(a[i]);
    if (i >= k) remove(a[i - k]);
    if (i >= k - 1) update_answer();
}
```

## Variable Window
```cpp
int left = 0;
for (int right = 0; right < n; right++) {
    add(a[right]);
    while (invalid_window) {
        remove(a[left]);
        left++;
    }
    update_answer();
}
```

## Classic Problems
- Longest Substring Without Repeating Characters
- Minimum Window Substring
- Sliding Window Maximum

## Pitfalls
- Wrong add/remove order
- Using set when counts are needed
- Forgetting to update answer at correct stage
