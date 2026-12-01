// Feature: relational and logical operators, rejected programs.
void nothing(void) {}

int main(void) {
    int a[3];
    if (a) return 1;                         // expect: condition of 'if' must be
    while (a) { break; }                     // expect: condition of 'while' must be
    int x = nothing() && 1;                  // expect: void value used in operator
    int y = !nothing();                      // expect: void value used in operator
    int z = 1 < nothing();                   // expect: void value used in operator
    return 0;
}
