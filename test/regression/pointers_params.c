#include <stdio.h>

struct P { int x; int y; };
int gv = 3;

void inc(int *p) { *p = *p + 1; }
void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
int sum(int *a, int n) { int s = 0, i; for (i = 0; i < n; i++) s += a[i]; return s; }
int *firstbig(int *a, int n, int lim) {
    int i;
    for (i = 0; i < n; i++) if (a[i] > lim) return &a[i];
    return NULL;
}
void setbox(int v) { int *p = &v; *p = *p * 2; printf("box %d\n", v); }
int rec(int n, int *acc) { if (n == 0) return *acc; *acc += n; return rec(n - 1, acc); }
void sort2(int a[], int n) {                 /* an int* argument goes to an array parameter */
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j + 1 < n - i; j++)
            if (a[j] > a[j + 1]) swap(&a[j], &a[j + 1]);
}

int main() {
    int x = 10, y = 20, i, acc = 0, total;
    int arr[5] = {5, 3, 9, 1, 7};
    int *p;
    struct P pt;

    inc(&x); inc(&x);
    swap(&x, &y);
    printf("%d %d\n", x, y);
    printf("%d %d\n", sum(arr, 5), sum(arr + 1, 3));
    p = firstbig(arr, 5, 6);
    printf("%d %d\n", *p, (int)(p - arr));
    printf("%d\n", firstbig(arr, 5, 99) == NULL);
    setbox(21);
    total = rec(5, &acc);
    printf("%d %d\n", total, acc);
    pt.x = 1; pt.y = 2;
    inc(&pt.y); p = &pt.x; (*p)++;
    printf("%d %d\n", pt.x, pt.y);
    sort2(arr, 5);
    for (i = 0; i < 5; i++) printf("%d ", arr[i]);
    printf("\n");
    inc(&gv);
    printf("%d\n", gv);
    for (p = &i, *p = 0; *p < 3; (*p)++) printf("i=%d ", i);
    printf("\n");
    scanf("%d", &x);
    p = &y;
    scanf("%d", p);
    printf("%d %d\n", x, y);
    return 0;
}
