// Covers: constant if, code after return, goto to the next label, jump threading, float branches
int pick(int x) {
    if (1) {
        if (x > 3) return 10;
        return 20;
    }
    return 99;
}
int main(void) {
    int i = 0, n = 0;
    float f = 2.5;
    goto skip;
skip:
    if (0) printf("never\n");
    while (i < 5) {
        if (i == 2) { i++; continue; }
        n += i;
        i++;
    }
    printf("%d %d %d\n", n, pick(2), pick(7));
    if (f > 1.0) printf("big\n"); else printf("small\n");
    if (!(f < 1.0)) printf("not small\n");
    for (;;) { if (n > 0) break; }
    do { n--; } while (n > 5);
    printf("%d\n", n);
    return 0;
}
