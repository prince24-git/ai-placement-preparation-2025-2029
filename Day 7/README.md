# Day 7 - First Duplicate in an Array

## Meaning of "first duplicate"
Scan from left to right and return the first value whose second occurrence is reached. For `[2, 1, 3, 5, 3, 2]`, the answer is `3`: its repeat is encountered before the repeat of `2`.

## Basic approach: nested loops
For each index `i` from left to right, compare the current value with every earlier value (`0` through `i-1`). Return as soon as a match is found. This preserves the definition of first duplicate.

- Time: `O(n^2)` comparisons in the worst case.
- Extra space: `O(1)`.

## Optimized general approach: hash set
Scan once while storing values already seen. If the current value is already in the set, return it immediately.

- Expected/average time: `O(n)`.
- Extra space: `O(n)`.
- Hash-table worst case: `O(n^2)` if many values collide. The C version uses open addressing and a mixed integer hash.

The array itself takes `O(n)` input space in either approach; extra space above excludes the input array.

## When can extra space be O(1)?
Only when values follow a known constraint, such as all values being in `1..n`, an in-place marking method may work. That method changes the array and is not valid for arbitrary integers, so the programs here use a hash set.

## Example

Input:
```text
6
2 1 3 5 3 2
```

Output:
```text
First duplicate: 3
```

If no value repeats, the programs print `No duplicate found`.
