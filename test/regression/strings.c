// char* strings: literals, indexing, passing to functions, printf %s.
#include <stdio.h>

int count_char(char *s, char c) {
    int i = 0, n = 0;
    while (s[i] != 0) {
        if (s[i] == c) n++;
        i++;
    }
    return n;
}

int main(void) {
    char *msg = "banana";
    char buf[8] = "apple";
    printf("%s %d %d\n", msg, count_char(msg, 'a'), count_char(buf, 'p'));
    msg = buf;
    printf("%s %c\n", msg, msg[0]);
    return 0;
}
