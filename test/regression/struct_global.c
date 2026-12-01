#include <stdio.h>

struct Config { int width; int height; float ratio; };
typedef struct { int hits; int misses; } Stats;

struct Config cfg = {640, 480, 1.25};
Stats stats;
Stats table[3];
static struct Config saved;

void hit(int n) { stats.hits += n; table[n % 3].hits++; }

int bump() {
    static Stats calls;          /* static local struct */
    calls.hits++;
    return calls.hits;
}

int main() {
    int i;
    saved = cfg;
    cfg.width = 800;
    for (i = 0; i < 7; i++) hit(i);
    stats.misses = 2;
    printf("%d %d %f\n", cfg.width, cfg.height, cfg.ratio);
    printf("%d %d %d\n", saved.width, saved.height, (int)(saved.ratio * 4));
    printf("%d %d | %d %d %d\n", stats.hits, stats.misses, table[0].hits, table[1].hits, table[2].hits);
    bump(); bump();
    printf("%d\n", bump());
    return 0;
}
