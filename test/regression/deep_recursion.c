int sum(int n) { if (n == 0) return 0; return n + sum(n - 1); }
int ack(int m, int n) {
    if (m == 0) return n + 1;
    if (n == 0) return ack(m - 1, 1);
    return ack(m - 1, ack(m, n - 1));
}
int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
int main(void) {
    printf("%d\n", sum(5000));
    printf("%d\n", ack(2, 3));
    printf("%d\n", gcd(1071, 462));
    printf("%d\n", fib(15));
    return 0;
}
