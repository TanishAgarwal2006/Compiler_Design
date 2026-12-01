int x = 1;
int f(void) { return x; }
int main(void) {
    int x = 2;
    { int x = 3; { int x = 4; printf("%d ", x); } printf("%d ", x); }
    printf("%d %d\n", x, f());
    for (int x = 7; x < 8; x++) printf("%d ", x);
    printf("%d\n", x);
    int y = y = 5; printf("%d\n", y);
    return 0;
}
