// Feature: functions and recursion, edge cases.
// Many arguments (more than the argument registers), arguments that are calls, argument conversion,
// result conversion, recursion depth, recursion with arrays, parameter changed inside the function,
// return from the middle of a loop, void function with an early return.
#include <stdio.h>

int sum8(int a, int b, int c, int d, int e, int f, int g, int h) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h;
}

float average(int a, int b) { return (a + b) / 2.0f; }      // int arguments, float result
int truncated(float x) { return x; }                        // float argument and result converted to int
char low_byte(int x) { return x; }                          // result narrowed to char

int depth(int n) { return n == 0 ? 0 : 1 + depth(n - 1); }  // 5000 nested calls

int sum_array(int v[], int n) { return n == 0 ? 0 : v[n - 1] + sum_array(v, n - 1); }

int countdown(int n) { int steps = 0; while (n > 0) { n = n - 1; steps = steps + 1; } return steps; }

int find_first_negative(int v[], int n) {
    for (int i = 0; i < n; i = i + 1) if (v[i] < 0) return i;
    return -1;
}

void say_positive(int n) {
    if (n <= 0) return;                                      // early return from a void function
    printf("%d is positive\n", n);
}

int ack(int m, int n) { return m == 0 ? n + 1 : (n == 0 ? ack(m - 1, 1) : ack(m - 1, ack(m, n - 1))); }

int main(void) {
    printf("[more arguments than registers]\n");
    printf("%d\n", sum8(1, 1, 1, 1, 1, 1, 1, 1));
    printf("%d\n", sum8(1, 2, 3, 4, 5, 6, 7, 8));

    printf("[conversions of arguments and results]\n");
    printf("%f %d %d\n", average(3, 4), truncated(7.9f), truncated(-7.9f));
    printf("%d %d\n", low_byte(321), low_byte(-1));
    printf("%f\n", average('a', 'c'));

    printf("[recursion depth and recursion over an array]\n");
    printf("%d\n", depth(5000));
    int v[5] = {5, 4, 3, 2, 1};
    printf("%d\n", sum_array(v, 5));
    printf("%d\n", ack(2, 3));

    printf("[parameter is a copy]\n");
    int n = 5;
    printf("%d %d\n", countdown(n), n);

    printf("[early return]\n");
    int w[4] = {3, 1, -2, 9};
    printf("%d %d\n", find_first_negative(w, 4), find_first_negative(v, 5));
    say_positive(3);
    say_positive(-3);
    return 0;
}
