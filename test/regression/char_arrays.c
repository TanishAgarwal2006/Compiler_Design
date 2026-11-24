char msg[] = "global";
int main(void) {
    char s[10] = "hello";
    char t[6];
    char *p = "world";
    int i, n = 0;
    printf("%s %s\n", s, msg);
    s[0] = 'H'; s[5] = '!'; s[6] = 0;
    printf("%s\n", s);
    for (i = 0; s[i] != 0; i++) n++;
    printf("%d\n", n);
    for (i = 0; i < 5; i++) t[i] = p[4 - i];
    t[5] = '\0';
    printf("%s %c %c\n", t, p[0], "xyz"[1]);
    for (i = 0; i < 5; i++) t[i] = t[i] - 32;
    printf("%s\n", t);
    t[0] = 200;
    printf("%d\n", t[0]);
    char grid[2][3] = {{'a', 'b', 'c'}, {'d', 'e', 'f'}};
    printf("%c%c\n", grid[0][2], grid[1][0]);
    return 0;
}
