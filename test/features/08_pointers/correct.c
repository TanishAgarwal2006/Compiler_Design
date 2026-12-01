// Feature: pointers.
// Typical use: address-of, dereference, writing through a pointer, swap, pointers and arrays,
// pointer arithmetic, pointers as parameters and results, NULL, multi-level pointers.
#include <stdio.h>

void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

void minmax(int v[], int n, int *lo, int *hi) {       // two results through pointers
    *lo = v[0]; *hi = v[0];
    for (int i = 1; i < n; i = i + 1) {
        if (v[i] < *lo) *lo = v[i];
        if (v[i] > *hi) *hi = v[i];
    }
}

int *larger(int *a, int *b) { return *a > *b ? a : b; }   // pointer as result

int main(void) {
    printf("[address-of and dereference]\n");
    int x = 10;
    int *p = &x;
    *p = *p + 5;
    printf("%d %d\n", x, *p);
    int *q = p;                                        // both point at x
    *q = 1;
    printf("%d %d %d\n", x, *p, p == q);

    printf("[swap and two results]\n");
    int a = 3, b = 9;
    swap(&a, &b);
    printf("%d %d\n", a, b);
    int v[5] = {4, -2, 17, 8, 0}, lo, hi;
    minmax(v, 5, &lo, &hi);
    printf("%d %d\n", lo, hi);
    int *big = larger(&a, &b);
    *big = 0;
    printf("%d %d\n", a, b);

    printf("[pointers and arrays]\n");
    int arr[4] = {10, 20, 30, 40};
    int *r = arr;                                      // an array name is a pointer to element 0
    printf("%d %d %d %d\n", *r, r[1], *(r + 2), *(arr + 3));
    r = r + 1;
    printf("%d %d\n", *r, r[-1]);
    r++;
    *r = 99;
    printf("%d %d\n", arr[2], (int)(r - arr));         // difference counts elements
    int *end = arr + 4;
    int total = 0;
    for (int *s = arr; s < end; s++) total = total + *s;
    printf("%d\n", total);

    printf("[NULL and pointer to pointer]\n");
    int *nothing = NULL;
    printf("%d %d\n", nothing == NULL, p != NULL);
    int **pp = &p;
    **pp = 77;
    printf("%d %d\n", x, **pp);
    int y = 5;
    *pp = &y;                                          // change what p points to
    printf("%d\n", *p);
    return 0;
}
