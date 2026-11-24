"""C prelude: malloc, calloc, realloc and free written in the compiler's own C subset.

Added to a program (before its own declarations) only when the source mentions one of the four names, so other
programs are unchanged. The allocator is a first-fit free list on top of the `__sbrk` builtin (SPIM syscall 9):
each block has an 8-byte header [size, next free block] followed by the payload; free() pushes the block on the
list and malloc() reuses the first block that is big enough (blocks are never split or merged).
"""
import re

NAMES = re.compile(r"\b(malloc|calloc|realloc|free)\b")

SOURCE = r"""
int *__free_list;

void *malloc(int n) {
    int *b = __free_list, *prev = NULL;
    n = (n + 7) / 8 * 8;
    if (n < 8) n = 8;
    while (b) {
        if (b[0] >= n) {
            if (prev) ((int **)prev)[1] = ((int **)b)[1];
            else __free_list = ((int **)b)[1];
            return b + 2;
        }
        prev = b;
        b = ((int **)b)[1];
    }
    b = (int *)__sbrk(n + 8);
    b[0] = n;
    return b + 2;
}

void free(void *p) {
    int *b;
    if (!p) return;
    b = (int *)p - 2;
    ((int **)b)[1] = __free_list;
    __free_list = b;
}

void *calloc(int n, int size) {
    int total = n * size, i;
    char *p = (char *)malloc(total);
    for (i = 0; i < total; i++) p[i] = 0;
    return p;
}

void *realloc(void *p, int n) {
    int *b, old, i;
    char *d, *s;
    if (!p) return malloc(n);
    b = (int *)p - 2;
    old = b[0];
    if (old >= n) return p;
    d = (char *)malloc(n);
    s = (char *)p;
    for (i = 0; i < old; i++) d[i] = s[i];
    free(p);
    return d;
}
"""


def needs_prelude(code: str) -> bool:
    return NAMES.search(code) is not None
