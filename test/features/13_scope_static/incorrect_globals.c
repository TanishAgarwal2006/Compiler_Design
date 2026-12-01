// Feature: scope and static, rejected programs: bad global declarations and initialisers.
// Each marked line must give exactly the error named in its trailing comment.
int x;
int x;                                       // expect: redeclaration of 'x'
int init_from_call(void) { return 1; }
int bad = init_from_call();                  // expect: not a constant expression
int k = 1;
int arr[2] = {k, 2};                         // expect: is not constant
int v;
int *gp = &v;                                // expect: initializer of global pointer 'gp' must be NULL
char *gs = 5;                                // expect: cannot initialize 'gs' of type char* with a value of type int

int fn;
int fn(void) { return 0; }                  // expect: redeclared as a different kind of symbol

int main(void) { return 0; }
