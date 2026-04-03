# Common Bug Checklist

## General
- Initialize variables before use
- Check empty input early
- Use long long where sums can overflow
- Verify 0-based vs 1-based indexing

## Two Pointers / Window
- Ensure pointer movement always progresses
- Validate loop condition to avoid infinite loops
- Update answer at the correct time

## Graph
- Correct edge direction
- Reset visited per test case
- Detect cycles where required

## DP
- Base cases correct?
- Transition uses valid indices?
- Loop order matches dependency

## Implementation
- Handle duplicates intentionally
- Test smallest and largest constraints
- Validate with at least one adversarial case
