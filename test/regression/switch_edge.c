int classify(char c) {
    switch (c) {
        case 'a': case 'e': case 'i': case 'o': case 'u': return 1;
        default: return 0;
        case ' ': return 2;
    }
}
int main(void) {
    int i, n = 0;
    for (i = 0; i < 12; i++) {
        switch (i % 4) {
            case 0: n += 1;
            case 1: n += 10; break;
            case 2: continue;
            default: n += 100;
        }
        n += 1000;
    }
    printf("%d\n", n);
    printf("%d %d %d\n", classify('e'), classify('z'), classify(' '));
    int k = 5;
    switch (k) { case 1: printf("one\n"); }
    switch (k) { }
    switch (k) { case 5: { int t = 9; printf("t=%d\n", t); } break; case 6: break; }
    switch (k) {
        case 5:
            switch (k + 1) { case 6: printf("inner\n"); break; default: printf("no\n"); }
            printf("after inner\n");
            break;
    }
    switch (-3) { case -3: printf("neg\n"); break; }
    return 0;
}
