// Covers: inlining of small functions (with branches and labels), self tail calls turned into loops (-O2), argument swap in a tail call, array parameter in a tail call. (depth 4000: SPIM's stack holds about 5000 frames, see deep_recursion, so -O0/-O1 must not overflow it)
#include <stdio.h>

int sq(int x) {
    return x * x;
}

int dist(int a, int b) {
    int d = a - b;
    if (d < 0) d = -d;
    return d;
}

int count(int n, int acc) {
    if (n == 0) return acc;
    return count(n - 1, acc + n % 7);
}

int swirl(int a, int b, int k) {
    if (k == 0) return a * 10 + b;
    return swirl(b, a, k - 1);
}

int total(int v[], int i, int n, int acc) {
    if (i >= n) return acc;
    return total(v, i + 1, n, acc + v[i]);
}

int main(void) {
    int v[5] = {4, 8, 15, 16, 23};
    int i;
    int s = 0;
    for (i = 0; i < 6; i++) s = s + sq(i) + dist(i, 3);
    printf("%d\n", s);
    printf("%d\n", count(4000, 0));
    printf("%d\n", swirl(1, 2, 3));
    printf("%d\n", total(v, 0, 5, 0));
    return 0;
}
