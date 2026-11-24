// char* string variables: initialised from literals, copied, reassigned.
#include <stdio.h>

char *msg = "global string";

int main(void) {
    char *s = "hello";
    char *t;
    printf("%s %s\n", msg, s);
    t = s;
    s = "world";
    printf("%s %s\n", s, t);
    msg = "changed";
    printf("%s\n", msg);
    return 0;
}
