// Prototypes, recursion, mutual recursion, array and string parameters.
#include <stdio.h>

int is_even(int n);
int is_odd(int n);

int fact(int n) {
    if (n <= 1) return 1;
    return n * fact(n - 1);
}

int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

int is_even(int n) {
    if (n == 0) return 1;
    return is_odd(n - 1);
}

int is_odd(int n) {
    if (n == 0) return 0;
    return is_even(n - 1);
}

int sum(int a[], int n) {
    int i, s = 0;
    for (i = 0; i < n; i++) s += a[i];
    return s;
}

int trace(int m[][3], int rows) {
    int i, t = 0;
    for (i = 0; i < rows; i++) t += m[i][i];
    return t;
}

int length(char s[]) {
    int n = 0;
    while (s[n] != 0) n++;
    return n;
}

void greet(void) {
    printf("hello\n");
}

int main(void) {
    int v[4] = {1, 2, 3, 4};
    int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
    char w[] = "recursion";
    greet();
    printf("%d %d %d %d\n", fact(5), fib(10), is_even(10), is_odd(7));
    printf("%d %d %d\n", sum(v, 4), trace(m, 2), length(w));
    return 0;
}
