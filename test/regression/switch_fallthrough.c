int main(void) {
    int i;
    for (i = 0; i < 7; i++) {
        switch (i) {
            case 0: printf("zero ");
            case 1: printf("one "); break;
            case 2: { printf("two "); }
            default: printf("dflt ");
            case 4: printf("four "); break;
            case 5: continue;
        }
        printf("| ");
    }
    printf("\n");
    char c = 'b';
    switch (c) { case 'a': printf("A\n"); break; case 'b': printf("B\n"); case 'c': printf("C\n"); }
    switch (i) { case 100: printf("no\n"); }
    switch (3) { case 3: printf("const\n"); break; }
    i = 1;
    switch (i) { case 1: i = 2; case 2: printf("i=%d\n", i); }
    return 0;
}
