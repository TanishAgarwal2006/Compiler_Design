int n = 0;
int main(void) {
    int a = 0, b = 5, c;
    if (a && (b = 9)) printf("x\n");
    if (a || (b = 7)) printf("b=%d\n", b);
    if (b > 3 && !a || (n = 1)) printf("n=%d\n", n);
    c = (a && b) || (b && !a);
    printf("c=%d\n", c);
    c = a || 0;
    printf("c=%d\n", c);
    c = (b == 7) && (a < 1) && (b != 3);
    printf("c=%d\n", c);
    float f = 0.0;
    if (f) printf("f true\n"); else printf("f false\n");
    f = 2.5;
    if (f && b) printf("both\n");
    if (!(a < b && f > 1.0)) printf("no\n"); else printf("yes\n");
    while (a < 3 && b > 0) { a++; b -= 3; }
    printf("a=%d b=%d\n", a, b);
    if (1 || (a = 99)) printf("a=%d\n", a);
    return 0;
}
