#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// We define FACT_MAX as 20 because 21! overflows a 64-bit long long.
#define FACT_MAX 20

// Function to calculate factorial using a 64-bit integer (long long)
long long factorial(int n) {
    long long res = 1;
    for (int i = 2; i <= n; i++) {
        res *= i;
    }
    return res;
}

int
main(int argc, char *argv[])
{
    // 1. Combined Argument Count and Help Check
    // Checks if argc is not 2, OR if the first argument (if it exists) is "?".
    if (argc != 2 || (argc > 1 && strcmp(argv[1], "?") == 0))
    {
        printf("Usage: fact <non-negative integer>\n");
        exit(1);
    }

    // 2. Argument Validation and Conversion
    int num = atoi(argv[1]);

    if (num < 0) {
        // Raise error for negative input
        printf("Error: Factorial is only defined for non-negative integers.\n");
        exit(1);
    }

    // 3. Overflow Check (Max 20! for 64-bit)
    if (num >= FACT_MAX) {
        printf("Error: Input %d is too large. Result will overflow standard integer types (Max less than %d! for 64-bit).\n", num, FACT_MAX);
        exit(1);
    }

    // 4. Calculate and Print Result
    long long result = factorial(num);

    // FIX: Using '%lld' to correctly print the 'long long int' result.
    printf("%d! = %lld\n", num, result);

    exit(0);
}
