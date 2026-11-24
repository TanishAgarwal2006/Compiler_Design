#include <stdio.h>

struct Item { int key; int vals[2]; };
struct Cell { int a; float f; };

int main() {
    struct Item items[4];
    struct Item tmp;
    struct Cell grid[2][3];
    int i, j, swapped;

    for (i = 0; i < 4; i++) {
        items[i].key = (i * 7 + 3) % 5;
        items[i].vals[0] = i;
        items[i].vals[1] = i * 10;
    }
    /* bubble sort: whole structs are swapped through tmp */
    do {
        swapped = 0;
        for (i = 0; i < 3; i++) {
            if (items[i].key > items[i + 1].key) {
                tmp = items[i];
                items[i] = items[i + 1];
                items[i + 1] = tmp;
                swapped = 1;
            }
        }
    } while (swapped);
    for (i = 0; i < 4; i++)
        printf("%d:%d,%d ", items[i].key, items[i].vals[0], items[i].vals[1]);
    printf("\n");

    for (i = 0; i < 2; i++)
        for (j = 0; j < 3; j++) {
            grid[i][j].a = i * 3 + j;
            grid[i][j].f = grid[i][j].a / 2.0;
        }
    grid[1][2] = grid[0][1];
    for (i = 0; i < 2; i++)
        for (j = 0; j < 3; j++)
            printf("%d/%f ", grid[i][j].a, grid[i][j].f);
    printf("\n");
    printf("%d %d\n", (int)sizeof(items), (int)(sizeof(items) / sizeof(items[0])));
    return 0;
}
