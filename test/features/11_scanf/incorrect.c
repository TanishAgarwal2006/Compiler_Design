// Feature: scanf, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int n, x;
    float f;
    char s[8];
    scanf("%d");                             // expect: scanf format has 1 conversion(s) but 0 argument(s)
    scanf("%d %d", &n);                      // expect: scanf format has 2 conversion(s) but 1 argument(s)
    scanf("%d", n);                          // expect: needs the address of a variable
    scanf("%d", &f);                         // expect: scanf %d needs the address of a int variable
    scanf("x %d", &n);                       // expect: scanf format may contain only conversions
    scanf("%s", &n);                         // expect: scanf %s needs a char array name
    scanf(5, &n);                            // expect: format
    scanf("%d", &x, &n);                     // expect: scanf format has 1 conversion(s) but 2 argument(s)
    return 0;
}
