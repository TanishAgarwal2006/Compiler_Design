// Feature: scope, global variables and static.
// Typical use: block scope, shadowing, global counters, static local that remembers its value,
// static global and static function.
#include <stdio.h>

int total = 100;                                      // global, visible everywhere below
static int hidden = 7;                                // static global: private to this file
const int LIMIT = 3;

static int helper(int x) { return x + hidden; }       // static function

int ticket(void) {
    static int next = 1;                              // initialised once, kept between calls
    next = next + 1;
    return next - 1;
}

void add_to_total(int n) { total = total + n; }

int main(void) {
    printf("[globals]\n");
    add_to_total(5);
    printf("%d %d %d\n", total, hidden, LIMIT);
    printf("%d\n", helper(3));

    printf("[static local keeps its value]\n");
    int t1 = ticket();
    int t2 = ticket();
    int t3 = ticket();
    printf("%d %d %d\n", t1, t2, t3);

    printf("[block scope and shadowing]\n");
    int x = 1;
    {
        int x = 2;
        printf("inner %d\n", x);
        {
            int x = 3;
            printf("innermost %d\n", x);
        }
        printf("inner again %d\n", x);
    }
    printf("outer %d\n", x);

    printf("[a local hides a global with the same name]\n");
    int total = 5;
    printf("%d\n", total);
    add_to_total(1);
    printf("%d\n", total);                            // the local is unchanged
    return 0;
}
