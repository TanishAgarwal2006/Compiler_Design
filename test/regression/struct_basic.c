#include <stdio.h>

struct Point { int x; int y; };
struct Rec { int id; float score; char grade; int hist[3]; };
typedef struct { int lo; int hi; } Range;

int main() {
    struct Point p = {3, 4};
    struct Point q;
    struct Rec r = {7, 2.5, 'B'};
    Range rg = {10};
    int i, total = 0;

    q.x = p.x * 2;
    q.y = p.y - 10;
    printf("%d %d %d %d\n", p.x, p.y, q.x, q.y);

    r.hist[0] = 1; r.hist[1] = 2; r.hist[2] = 3;
    for (i = 0; i < 3; i++) total += r.hist[i] * (i + 1);
    r.score *= 2;
    r.grade++;
    printf("%d %f %c %d\n", r.id, r.score, r.grade, total);

    rg.hi = rg.lo + 5;
    printf("%d %d\n", rg.lo, rg.hi);

    {
        struct Point p;              /* shadows the outer p and its members */
        p.x = 100; p.y = 200;
        printf("%d\n", p.x + p.y);
    }
    printf("%d\n", p.x + p.y);

    p.x += 10; p.y <<= 2; p.x--;
    printf("%d %d\n", p.x, p.y);
    scanf("%d %d", &q.x, &q.y);
    printf("%d\n", q.x * q.y);
    printf("%d %d %d\n", (int)sizeof(struct Point), (int)sizeof(Range), (int)sizeof(struct Rec));
    printf("%d\n", (int)sizeof(p));
    return 0;
}
