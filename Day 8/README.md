# Coding Activity - Prime Check and Optimization

## Task
Check whether an input number is prime and compare three divisor-search ranges using C's `time.h` clock.

## The three methods
1. Check divisors from `1` to `n`, count them, and accept `n` as prime when it has exactly two divisors.
2. Check divisors from `1` to `n/2`. Every proper divisor of `n` is at most `n/2`; a prime has only one divisor in this range, namely 1.
3. Check possible divisors from `2` through `sqrt(n)`. A composite number must have a factor no larger than its square root. The code uses `divisor <= n/divisor`, which is equivalent and avoids overflow from squaring the divisor.

## Time and space complexity

| Method | Time | Extra space |
|---|---:|---:|
| Loop through `n` | `O(n)` | `O(1)` |
| Loop through `n/2` | `O(n/2)`, which is `O(n)` | `O(1)` |
| Loop through `sqrt(n)` | `O(sqrt(n))` | `O(1)` |

The second method roughly halves the checks, but Big-O still simplifies to `O(n)`. The square-root method changes the growth from linear to square-root. For `n = 100,000,007`, the first method checks about 100 million candidates, the second about 50 million, and the third at most about 10,000 candidates.

For the third method, the program repeats the check 1,000 times and prints the average. This makes a very short run easier to measure with `clock()`; Methods 1 and 2 are measured once. All three should produce the same prime/not-prime result.

## Run in Windows Command Prompt

```text
gcc -O2 prime_check_benchmark.c -o prime_check_benchmark.exe
prime_check_benchmark.exe
```

Enter `100000007` to compare a large prime. The program accepts up to `1,000,000,000`; the linear methods can take a long time near that limit. The C code uses `uint64_t`, `inttypes.h` format macros, and `clock()`; timing values depend on the machine/compiler. `clock()` reports process CPU time and has finite resolution, so use timings as an experiment rather than a universal performance promise.

