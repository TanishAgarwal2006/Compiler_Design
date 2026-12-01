// Feature: functions and recursion.
// Typical use: parameters of several types, return values, void functions, calls inside expressions,
// declaration before definition, direct and mutual recursion.
#include <stdio.h>

int is_odd(int n);                                    // declaration before definition
int is_even(int n) { return n == 0 ? 1 : is_odd(n - 1); }
int is_odd(int n) { return n == 0 ? 0 : is_even(n - 1); }   // mutual recursion

int add(int a, int b) { return a + b; }
float half(int n) { return n / 2.0f; }
char next_letter(char c) { return c + 1; }
void banner(int width) { for (int i = 0; i < width; i = i + 1) printf("-"); printf("\n"); }

int fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }
int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
int power(int base, int exp) { return exp == 0 ? 1 : base * power(base, exp - 1); }

int main(void) {
    printf("[parameters and results]\n");
    printf("%d %f %c\n", add(3, 4), half(7), next_letter('a'));
    banner(8);

    printf("[calls inside expressions]\n");
    printf("%d\n", add(add(1, 2), add(3, add(4, 5))));
    printf("%d\n", add(2, 3) * add(4, 5));

    printf("[recursion]\n");
    printf("%d %d %d\n", fact(1), fact(5), fact(10));
    printf("%d %d %d\n", fib(0), fib(1), fib(15));
    printf("%d %d\n", gcd(48, 18), gcd(17, 5));
    printf("%d %d\n", power(2, 10), power(7, 0));

    printf("[mutual recursion]\n");
    printf("%d %d %d\n", is_even(10), is_odd(10), is_odd(7));
    return 0;
}
