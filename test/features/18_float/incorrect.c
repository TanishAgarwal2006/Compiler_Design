// Feature: float, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    float f = 1.5f;
    int a = f % 2;                           // expect: operator '%' needs int or char operands
    int b = f & 1;                           // expect: operator '&' needs int or char operands
    int c = ~f;                              // expect: operator '~' needs an int or char operand
    f <<= 1;                                 // expect: needs int or char operands
    int arr[3];
    c = arr[f];                              // expect: array index must be an int or char
    switch (f) { case 1: break; }            // expect: switch
    switch (c) { case 1.5: break; }          // expect: case value must be an integer constant
    printf("%d", f);                         // expect: printf %d cannot print a value of type float
    scanf("%d", &f);                         // expect: scanf %d needs the address of a int variable
    return 0;
}
