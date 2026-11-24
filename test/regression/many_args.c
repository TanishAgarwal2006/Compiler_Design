// Covers: more than 4 arguments (stack passing), int/float/char/array mixed, recursion with 6 args.
#include <stdio.h>

int sum7(int a, int b, int c, int d, int e, int f, int g) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g;
}

float mix(int a, float x, int b, float y, int c, float z, char d, int e) {
    return a * x + b * y + c * z + d + e;
}

int walk(int arr[], int i, int n, int acc, int mul, int add) {
    if (i == n) return acc;
    return walk(arr, i + 1, n, acc * mul + arr[i] + add, mul, add);
}

int main(void) {
    int v[5] = {1, 2, 3, 4, 5};
    printf("%d\n", sum7(1, 2, 3, 4, 5, 6, 7));
    printf("%f\n", mix(1, 1.5, 2, 2.25, 3, 0.5, 'A', 10));
    printf("%d\n", walk(v, 0, 5, 0, 3, 1));
    return 0;
}
