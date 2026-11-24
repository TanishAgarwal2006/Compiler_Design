// Feature: functions, rejected programs: bad function definitions, prototypes and parameters.
// Each marked line must give exactly the error named in its trailing comment.
int f(int a) { return a; }
int f(int a) { return a + 1; }               // expect: redefinition of function 'f'
int g(int a);
float g(int a);                              // expect: conflicting types for 'g'
int dup(int a, int a) { return 0; }          // expect: duplicate parameter 'a'
int nameless(int) { return 0; }              // expect: parameter name omitted
int voidparam(void x) { return 0; }          // expect: parameter cannot have type void
int shadow(int a) { int a = 2; return a; }   // expect: redeclaration of 'a'
int no_value(void) { return; }               // expect: should return a value
void has_value(void) { return 1; }           // expect: should not return a value
int wrong_type(void) { return "hi"; }        // expect: cannot return a value of type char*
int print_int(int a) { return a; }           // expect: 'print_int' is a reserved name

int main(void) { return 0; }
