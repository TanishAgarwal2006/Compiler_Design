// Feature: printf, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
void nothing(void) {}

int main(void) {
    int x = 5;
    printf();                                // expect: needs a format string
    printf(x);                               // expect: the format of printf must be a string literal
    printf("%d %d", 1);                      // expect: printf format has 2 conversion(s) but 1 argument(s)
    printf("%d", 1, 2);                      // expect: printf format has 1 conversion(s) but 2 argument(s)
    printf("%d", 1.5);                       // expect: printf %d cannot print a value of type float
    printf("%s", 7);                         // expect: printf %s
    printf("%.2f", 1.5);                     // expect: unsupported format specifier '%.2f'
    printf("%5d", x);                        // expect: unsupported format specifier
    printf("%d", nothing());                 // expect: void
    return 0;
}
