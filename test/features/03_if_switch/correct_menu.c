// Feature: if and switch, second program: realistic decision code.
// Typical use: an if-else chain that classifies a score, a switch over characters inside a loop that
// acts as a tiny command interpreter, and a switch on a computed value with a default.
#include <stdio.h>

char grade(int score) {
    if (score >= 90) return 'A';
    else if (score >= 80) return 'B';
    else if (score >= 70) return 'C';
    else if (score >= 60) return 'D';
    else return 'F';
}

int days_in_month(int month, int leap) {
    switch (month) {
        case 2: return leap ? 29 : 28;
        case 4: case 6: case 9: case 11: return 30;
        default: return 31;
    }
}

int main(void) {
    printf("[if-else chain]\n");
    int scores[6] = {95, 85, 72, 64, 12, 90};
    for (int i = 0; i < 6; i = i + 1) printf("%c", grade(scores[i]));
    printf("\n");

    printf("[switch as a command interpreter]\n");
    char program[12] = "++*+-x--!+?";
    int acc = 0;
    for (int i = 0; program[i] != 0; i = i + 1) {
        switch (program[i]) {
            case '+': acc = acc + 1; break;
            case '-': acc = acc - 1; break;
            case '*': acc = acc * 5; break;
            case '!': printf("acc=%d\n", acc); break;
            case 'x': acc = 0; break;
            default: printf("unknown command %c\n", program[i]);
        }
    }
    printf("final=%d\n", acc);

    printf("[switch on a computed value with a default]\n");
    int total = 0;
    for (int m = 1; m <= 12; m = m + 1) total = total + days_in_month(m, 0);
    printf("%d %d\n", total, days_in_month(2, 1));
    return 0;
}
