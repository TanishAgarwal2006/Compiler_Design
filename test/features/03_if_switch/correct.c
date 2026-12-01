// Feature: if/else and switch.
// Typical use: else-if chains, nested if, dangling else, switch with break, fall-through, default.
#include <stdio.h>

int grade(int score) {
    if (score >= 90) return 4;
    else if (score >= 80) return 3;
    else if (score >= 70) return 2;
    else if (score >= 60) return 1;
    else return 0;
}

int days_in_month(int m) {
    switch (m) {
        case 2: return 28;
        case 4: case 6: case 9: case 11: return 30;     // several labels, one body
        default: return 31;
    }
}

int main(void) {
    printf("[if / else if / else]\n");
    printf("%d %d %d %d %d\n", grade(95), grade(85), grade(75), grade(65), grade(10));

    printf("[nested if and dangling else]\n");
    int a = 1, b = 0;
    if (a) if (b) printf("both\n"); else printf("a only\n");     // else belongs to the inner if
    if (a == 0) printf("no\n");
    if (b == 0) { printf("b is zero\n"); } else { printf("b is not zero\n"); }

    printf("[switch with break]\n");
    for (int k = 0; k < 4; k = k + 1) {
        switch (k) {
            case 0: printf("zero\n"); break;
            case 1: printf("one\n"); break;
            case 2: printf("two\n"); break;
            default: printf("many\n"); break;
        }
    }

    printf("[switch fall-through]\n");
    int level = 2;
    switch (level) {
        case 3: printf("three ");
        case 2: printf("two ");
        case 1: printf("one ");
        case 0: printf("go\n");
    }

    printf("[switch on char and on expression]\n");
    char op = '*';
    switch (op) {
        case '+': printf("%d\n", 6 + 3); break;
        case '*': printf("%d\n", 6 * 3); break;
        default: printf("?\n");
    }
    switch (7 % 4) { case 3: printf("rem 3\n"); break; default: printf("other\n"); }

    printf("[days in month]\n");
    printf("%d %d %d %d\n", days_in_month(1), days_in_month(2), days_in_month(4), days_in_month(12));
    return 0;
}
