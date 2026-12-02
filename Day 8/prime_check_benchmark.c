#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

#define MAX_BENCHMARK_INPUT UINT64_C(1000000000)
#define SQRT_REPETITIONS 1000

typedef int (*PrimeCheck)(uint64_t);

// Method 1: count all divisors from 1 through n.
static int is_prime_loop_to_n(uint64_t n) {
    uint64_t divisor_count = 0;
    for (uint64_t divisor = 1; divisor <= n; divisor++) {
        if (n % divisor == 0) {
            divisor_count++;
        }
    }
    return n >= 2 && divisor_count == 2;
}

// Method 2: count divisors from 1 through n/2.
// For n >= 2, a prime has exactly one such divisor: 1.
static int is_prime_loop_to_half(uint64_t n) {
    uint64_t divisor_count = 0;
    for (uint64_t divisor = 1; divisor <= n / 2; divisor++) {
        if (n % divisor == 0) {
            divisor_count++;
        }
    }
    return n >= 2 && divisor_count == 1;
}

// Method 3: a composite number has a factor no larger than sqrt(n).
// divisor <= n/divisor avoids multiplication overflow from divisor*divisor.
static int is_prime_loop_to_sqrt(uint64_t n) {
    if (n < 2) {
        return 0;
    }
    for (uint64_t divisor = 2; divisor <= n / divisor; divisor++) {
        if (n % divisor == 0) {
            return 0;
        }
    }
    return 1;
}

static double elapsed_seconds(clock_t start, clock_t finish) {
    return (double)(finish - start) / CLOCKS_PER_SEC;
}

static double time_once(PrimeCheck check, uint64_t n, int *answer) {
    clock_t start = clock();
    *answer = check(n);
    clock_t finish = clock();
    return elapsed_seconds(start, finish);
}

int main(void) {
    uint64_t n;
    printf("Enter a number (2 to 1000000000 recommended for this comparison): ");
    if (scanf("%" SCNu64, &n) != 1) {
        fprintf(stderr, "Invalid input. Enter a non-negative integer.\n");
        return 1;
    }
    if (n > MAX_BENCHMARK_INPUT) {
        fprintf(stderr, "For safety, this comparison accepts numbers up to 1000000000.\n");
        fprintf(stderr, "The first two methods take O(n) time and can run for a long time.\n");
        return 1;
    }

    int result_n, result_half, result_sqrt;
    double time_n = time_once(is_prime_loop_to_n, n, &result_n);
    double time_half = time_once(is_prime_loop_to_half, n, &result_half);

    // Repeat the fast method so clock() can measure it more clearly; report the average.
    volatile uint64_t measured_number = n;
    clock_t sqrt_start = clock();
    for (int repeat = 0; repeat < SQRT_REPETITIONS; repeat++) {
        result_sqrt = is_prime_loop_to_sqrt(measured_number);
    }
    clock_t sqrt_finish = clock();
    double time_sqrt_average = elapsed_seconds(sqrt_start, sqrt_finish) / SQRT_REPETITIONS;

    printf("\nInput: %" PRIu64 "\n", n);
    printf("Method 1 (loop 1..n):     %s | CPU time: %.6f seconds\n",
           result_n ? "Prime" : "Not prime", time_n);
    printf("Method 2 (loop 1..n/2):   %s | CPU time: %.6f seconds\n",
           result_half ? "Prime" : "Not prime", time_half);
    printf("Method 3 (loop to sqrt):  %s | avg CPU time: %.9f seconds (%d runs)\n",
           result_sqrt ? "Prime" : "Not prime", time_sqrt_average, SQRT_REPETITIONS);
    printf("\nAll methods agree: %s\n",
           result_n == result_half && result_half == result_sqrt ? "yes" : "NO");
    printf("clock() reports process CPU time; results vary by compiler and computer.\n");
    return 0;
}
