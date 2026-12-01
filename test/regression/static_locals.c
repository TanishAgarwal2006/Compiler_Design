// Covers: static locals: counter kept across calls, static array, initialised static,
// same name in two functions, static inside recursion, static in a nested block.
#include <stdio.h>

int next_id(void) {
    static int id = 100;
    return id++;
}

int calls(void) {
    static int n;            // zero-initialised
    n = n + 1;
    return n;
}

int total(int x) {
    static int sum = 0;
    sum += x;
    return sum;
}

int other(void) {
    static int n = 50;       // same name as in calls(): a different variable
    n += 5;
    return n;
}

void history(int v) {
    static int h[3] = {1, 2, 3};
    static int k = 0;
    h[k % 3] = v;
    k++;
    printf("%d %d %d\n", h[0], h[1], h[2]);
}

int depth(int n) {
    static int max_seen = 0;
    if (n > max_seen) max_seen = n;
    if (n < 5) depth(n + 1);
    return max_seen;
}

int main(void) {
    int i, a, b, c;
    for (i = 0; i < 3; i++) printf("%d ", next_id());
    printf("\n");
    calls(); calls();
    printf("%d %d\n", calls(), other());
    // Separate statements: the order in which printf arguments are evaluated is unspecified in C
    // (gcc goes right to left, this compiler left to right), so a test must not depend on it.
    a = total(5); b = total(10); c = total(1);
    printf("%d %d %d\n", a, b, c);
    for (i = 1; i <= 4; i++) history(i * 10);
    printf("%d\n", depth(0));
    {
        static int inner = 7;
        inner *= 2;
        printf("%d\n", inner);
    }
    return 0;
}
