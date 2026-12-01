int main(void) {
    int x = 100;
    x += 5; printf("%d\n", x);
    x -= 7; printf("%d\n", x);
    x *= 3; printf("%d\n", x);
    x /= 4; printf("%d\n", x);
    x %= 7; printf("%d\n", x);
    x <<= 4; printf("%d\n", x);
    x >>= 2; printf("%d\n", x);
    x &= 0x3C; printf("%d\n", x);
    x |= 0x41; printf("%d\n", x);
    x ^= 0xFF; printf("%d\n", x);
    float f = 2.0f; f += 1; f *= 2.5; f -= 0.5; f /= 2;
    printf("%f\n", f);
    char c = 120; c += 10; printf("%d\n", c);
    int a[3] = {1, 2, 3};
    int i = 0;
    a[i++] += 10; a[i++] *= 5; a[i] <<= 2;
    printf("%d %d %d %d\n", a[0], a[1], a[2], i);
    int p = 3, q = 4; p = q = p + q; printf("%d %d\n", p, q);
    return 0;
}
