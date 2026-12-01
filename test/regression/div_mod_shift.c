int main(void) {
    printf("%d %d %d %d\n", 7 / 2, -7 / 2, 7 / -2, -7 / -2);
    printf("%d %d %d %d\n", 7 % 3, -7 % 3, 7 % -3, -7 % -3);
    printf("%d %d %d\n", -16 >> 2, 1 << 30, 5 >> 1);
    printf("%d %d %d\n", ~0, ~5, -(-8));
    printf("%d %d\n", 5 & 3 | 8, 5 ^ 3 ^ 3);
    printf("%d %d %d\n", !0, !5, !!7);
    printf("%d %d\n", 3 < 4 == 1, 2 + 3 * 4 - 6 / 2);
    return 0;
}
