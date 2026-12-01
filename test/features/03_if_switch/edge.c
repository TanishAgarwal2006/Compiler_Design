// Feature: if/else and switch, edge cases.
// No default, default in the middle, empty case bodies, negative and constant-expression labels,
// nested switch, break inside a loop inside a switch, if without braces.
#include <stdio.h>

enum { LOW = 1, HIGH = LOW + 9 };

int main(void) {
    printf("[no default and no match]\n");
    int x = 99;
    switch (x) { case 1: printf("one\n"); break; case 2: printf("two\n"); break; }
    printf("after switch\n");

    printf("[default in the middle falls through]\n");
    for (int v = 0; v < 3; v = v + 1) {
        switch (v) {
            case 0: printf("zero "); break;
            default: printf("default ");
            case 2: printf("two "); break;
        }
        printf("| ");
    }
    printf("\n");

    printf("[negative labels and constant expressions]\n");
    int t = -3;
    switch (t) { case -3: printf("minus three\n"); break; case 2 * 2: printf("four\n"); break; }
    switch (10) { case HIGH: printf("high\n"); break; case LOW: printf("low\n"); break; }
    switch ('a') { case 'a' + 0: printf("letter a\n"); break; }

    printf("[nested switch]\n");
    int p = 1, q = 2;
    switch (p) {
        case 1:
            switch (q) { case 1: printf("1,1\n"); break; case 2: printf("1,2\n"); break; }
            printf("outer continues\n");
            break;
        case 2: printf("2\n"); break;
    }

    printf("[break inside a loop inside a switch leaves the loop only]\n");
    switch (1) {
        case 1:
            for (int i = 0; i < 5; i = i + 1) { if (i == 2) break; printf("i=%d ", i); }
            printf("\nstill in case 1\n");
    }

    printf("[continue inside a switch inside a loop]\n");
    for (int i = 0; i < 4; i = i + 1) {
        switch (i) { case 1: continue; case 3: break; default: printf("d%d ", i); }
        printf("e%d ", i);
    }
    printf("\n");

    printf("[if without braces, empty bodies]\n");
    int n = 5;
    if (n > 3) n = n + 1; else n = n - 1;
    if (n == 6) ; else printf("not reached\n");
    if (n != 6) {} else printf("n=%d\n", n);
    return 0;
}
