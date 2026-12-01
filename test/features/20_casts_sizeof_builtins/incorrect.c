// Feature: casts, sizeof and built-ins, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int x = 5;
    int a = (void)3;                         // expect: cannot cast to type
    int b = sizeof(void);                    // expect: sizeof applied to void
    int c = abs("a");                        // expect: cannot pass
    float d = sqrt(1.0, 2.0);                // expect: expects 1 argument(s) but 2 were given
    puts(5);                                 // expect: where char* is expected
    int *p = (int *)x;                       // expect: cannot cast int to int*
    return 0;
}
