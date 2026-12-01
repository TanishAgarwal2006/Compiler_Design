int main(void) {
    int total = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = i; j < 4; j++) total += i * j;
    }
    printf("%d\n", total);
    for (int i = 10; i > 7; i--) printf("%d ", i);
    printf("\n");
    int i = 99;
    for (int i = 0; i < 2; i++) { int i2 = i * 3; printf("%d ", i2); }
    printf("%d\n", i);
    for (;;) { total++; if (total > 30) break; }
    printf("%d\n", total);
    return 0;
}
