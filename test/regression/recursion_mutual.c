int is_even(int n);
int is_odd(int n);
int fact(int n) { if (n <= 1) return 1; return n * fact(n - 1); }
int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
int is_even(int n) { if (n == 0) return 1; return is_odd(n - 1); }
int is_odd(int n) { if (n == 0) return 0; return is_even(n - 1); }
int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
int ack(int m, int n) {
    if (m == 0) return n + 1;
    if (n == 0) return ack(m - 1, 1);
    return ack(m - 1, ack(m, n - 1));
}
int main(void) {
    int i;
    for (i = 0; i <= 10; i++) printf("%d ", fact(i));
    printf("\n");
    for (i = 0; i < 15; i++) printf("%d ", fib(i));
    printf("\n%d %d %d %d\n", is_even(10), is_odd(10), is_even(7), gcd(84, 36));
    printf("%d\n", ack(2, 3));
    printf("%d\n", fact(fib(5)) + gcd(fact(4), fib(8)));
    return 0;
}
