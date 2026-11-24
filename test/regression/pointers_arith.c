#include <stdio.h>

int garr[4] = {10, 20, 30, 40};
int *gptr;
float fl[3] = {1.5, 2.5, 3.5};

int slen(char *s) { int n = 0; while (*s) { n++; s++; } return n; }
void copyz(char *d, char *s) { while ((*d++ = *s++)) ; }

int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    int *p = arr, *q;
    float *fp;
    char buf[16];
    int i;

    printf("%d %d %d\n", *p, p[2], *(p + 4));
    p++; p += 2;
    printf("%d %d\n", *p, (int)(p - arr));
    p -= 1;
    printf("%d %d\n", *p, *(p - 1));
    q = &arr[4];
    printf("%d %d %d %d\n", (int)(q - p), p < q, q > p, p <= p);
    for (p = arr; p < arr + 5; p++) *p = *p * 2;
    for (i = 0; i < 5; i++) printf("%d ", arr[i]);
    printf("\n");
    p = arr; q = arr + 3;
    while (p != q) *p++ = 0;
    printf("%d %d %d %d\n", arr[0], arr[2], arr[3], arr[4]);
    gptr = garr;
    gptr[1] = 77; *(gptr + 2) += 1;
    printf("%d %d %d\n", garr[1], garr[2], *gptr);
    fp = fl + 1; *fp = *fp * 2; fp++;
    printf("%f %f %f\n", fl[0], fl[1], *fp);
    printf("%d %d\n", slen("hello"), slen("a"));
    copyz(buf, "copy me");
    printf("%s\n", buf);
    p = &arr[2];
    printf("%d %d\n", p[1], *(2 + p));
    p = arr;
    printf("%d\n", p && *p == 0);
    p = NULL;
    printf("%d\n", p && *p);
    return 0;
}
