#include <stdlib.h>

int cmp(const void* a, const void* b) {
    long la = *(long*)a;
    long lb = *(long*)b;
    if (la < lb) return -1;
    if (la > lb) return 1;
    return 0;
}

long pthFactor(long n, long p) {
    long* factors = (long*)malloc(sizeof(long) * 10000);
    if (!factors) return 0; 

    int count = 0;
    for (long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            factors[count++] = i;
            if (i != n / i) {
                factors[count++] = n / i;
            }
        }
    }

    qsort(factors, count, sizeof(long), cmp);

    long result;
    if (p > count || p < 1) {
        result = 0;
    } else {
        result = factors[p - 1];
    }

    free(factors);
    return result;
}