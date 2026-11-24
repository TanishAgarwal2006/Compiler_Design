int main(void) {
    int i, j, n = 0;
    for (i = 0; i < 5; i++) {
        if (i == 1) continue;
        for (j = 0; j < 5; j++) {
            if (j == 3) break;
            if (j == 1) continue;
            n += i * 10 + j;
            printf("%d ", i * 10 + j);
        }
        if (i == 3) break;
    }
    printf("\nn=%d\n", n);
    i = 0;
    while (1) { i++; if (i > 6) break; if (i % 2) continue; printf("w%d ", i); }
    do { i--; if (i == 4) continue; printf("d%d ", i); } while (i > 2);
    for (;;) { i += 5; if (i > 20) break; }
    printf("\ni=%d\n", i);
    return 0;
}
