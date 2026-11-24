int main(void) {
    int h = 0x1F, o = 017, b = 0b101;
    char c1 = 'A', c2 = '\n', c3 = '\\', c4 = '\'', c5 = '\0', c6 = '\t';
    printf("%d %d %d\n", h, o, b);
    printf("%d %d %d %d %d %d\n", c1, c2, c3, c4, c5, c6);
    printf("tab[\t] quote[\"] backslash[\\] pct[%%]\n");
    float f = 1.5f, g = .25, e = 1e2, k = 2.5e-1;
    printf("%f %f %f %f\n", f, g, e, k);
    printf("%d\n", 'a' + 1);
    printf("%c%c%c\n", 72, 'i', 33);
    return 0;
}
