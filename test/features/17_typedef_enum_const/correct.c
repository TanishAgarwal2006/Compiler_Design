// Feature: typedef, enum and const.
// Typical use: type aliases for scalars and arrays, enum constants with and without values,
// enum variables, const objects, a const or enum value as an array size.
#include <stdio.h>

typedef int Count;
typedef char Letter;
typedef int Row[4];
typedef struct { int w; int h; } Size;

enum Color { RED, GREEN = 5, BLUE };                  // 0, 5, 6
enum { MAX_ITEMS = 4 };                               // unnamed enum used for constants
const int LIMIT = 3;
const float PI = 3.5f;

int main(void) {
    printf("[typedef]\n");
    Count c = 12;
    Letter ch = 'Q';
    Row r;
    Size s;
    for (int i = 0; i < 4; i = i + 1) r[i] = i * c;
    s.w = 3; s.h = 4;
    printf("%d %c %d %d\n", c, ch, r[3], s.w * s.h);
    printf("%d\n", (int)sizeof(Row));

    printf("[enum]\n");
    enum Color paint = GREEN;
    printf("%d %d %d %d\n", RED, GREEN, BLUE, paint);
    paint = BLUE;
    if (paint == BLUE) printf("blue\n");
    switch (paint) { case RED: printf("r\n"); break; case BLUE: printf("b\n"); break; default: printf("?\n"); }

    printf("[const as sizes and values]\n");
    int table[LIMIT];
    int items[MAX_ITEMS];
    for (int i = 0; i < LIMIT; i = i + 1) table[i] = RED + GREEN + i;
    for (int i = 0; i < MAX_ITEMS; i = i + 1) items[i] = BLUE * i;
    printf("%d %d %d\n", table[2], items[3], LIMIT * 2);
    printf("%f\n", PI * 2);
    return 0;
}
