// Feature: char and strings, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    char c = "abc";                          // expect: cannot initialize 'c' of type char
    char s[2] = "abc";                       // expect: string initializer is too long
    char t[3] = "a\x";                       // expect: with no hex digits
    char *u[2] = {"a", "b"};                 // expect: initializer lists for arrays of strings
    int n[3] = "ab";                         // expect: cannot initialize array 'n'
    char *p = 5;                             // expect: cannot initialize 'p' of type char*
    puts(5);                                 // expect: where char* is expected
    printf("%d\x", 1);                       // expect: with no hex digits
    return 0;
}
