// Feature: structures, rejected programs: bad struct definitions and by-value use.
// Each marked line must give exactly the error named in its trailing comment.
struct A { int x; };
struct B { int x; };
struct A { int y; };                         // expect: redefinition of struct 'A'
struct D { int p; int p; };                  // expect: duplicate member 'p'
struct V { void m; };                        // expect: member 'm' has an invalid type
struct N { struct A inner; };                // expect: unsupported feature: nested structs
union U { int i; float f; };                 // expect: unsupported feature: union
struct S2 { int a = 1; };                   // expect: member initializers and member functions
int by_value(struct A a) { return 0; }       // expect: unsupported feature: struct parameters
struct A by_result(void) { struct A a; return a; }   // expect: unsupported feature: functions returning a struct

int main(void) { return 0; }
