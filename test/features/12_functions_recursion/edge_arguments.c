// Feature: functions and recursion, second edge program: argument passing.
// Edge cases: more than four arguments (the rest go on the stack), int and float mixed, nested calls
// as arguments, a char argument narrowing, arrays changed by the callee, globals changed by the callee.
#include <stdio.h>

int counter = 0;
int bump(void) { counter = counter + 1; return counter; }
int six(int a, int b, int c, int d, int e, int f) { return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f; }
float mix(int a, float b, int c, float d, int e, float f) { return a + b * c + d * e + f; }
int pick(char c) { return c; }
void fill(int a[], int n, int value) { for (int i = 0; i < n; i = i + 1) a[i] = value + i; }
int sub(int a, int b) { return a - b; }
int ten(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) {
    return a + b + c + d + e + f + g + h + i + j;
}

int main(void) {
    printf("[more than four arguments]\n");
    printf("%d\n", six(1, 2, 3, 4, 5, 6));
    printf("%d\n", ten(1, 2, 3, 4, 5, 6, 7, 8, 9, 10));
    printf("%f\n", mix(1, 2.5f, 3, 0.5f, 4, 1.25f));

    printf("[nested calls as arguments]\n");
    printf("%d\n", six(sub(5, 1), sub(sub(9, 4), 2), 1, 1, sub(10, 7), 0));

    printf("[an int that does not fit a char]\n");
    printf("%d %d\n", pick(65), pick(321));

    printf("[the callee changes the caller's array and the global]\n");
    int a[4] = {0, 0, 0, 0};
    fill(a, 4, 10);
    printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
    bump();
    bump();
    printf("counter=%d\n", counter);

    printf("[a call used as a statement and as a condition]\n");
    if (bump() == 3) printf("third bump\n");
    printf("%d\n", counter);
    return 0;
}
