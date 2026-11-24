// Covers: constant folding, propagation chains, algebraic identities, strength reduction
int main(void) {
    int a = 6, b = a * 7, c = b - 2, d;
    float f = 1.5, g;
    char ch = 65;
    d = (c + 0) * 1 + (a - a) + (b & -1) + (c | 0);
    printf("%d %d %d %d\n", a, b, c, d);
    d = c * 8 + c * -1 + c / 1 + c % 1;
    printf("%d\n", d);
    d = (a << 3) + (b >> 1) + (1 << 4) - (100 / 7) - (100 % 7) - (-100 / 7) - (-100 % 7);
    printf("%d\n", d);
    g = f * 2.0 + 0.25;
    printf("%f %d\n", g, (int)g);
    ch = ch + 2;
    printf("%c %d\n", ch, ch);
    d = (a == a) + (a != a) + (a < a) + (a <= a) + (b > 5) + (3 > 4);
    printf("%d\n", d);
    printf("%d\n", ~5 + -(-7) + !0 + !9);
    return 0;
}
