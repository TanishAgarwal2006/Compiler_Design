// Feature: functions, rejected programs: bad calls and names used inside main.
// Each marked line must give exactly the error named in its trailing comment.
int f(int a) { return a; }
int main(void) {
    void v;                                  // expect: variable 'v' declared void
    int x = f(1, 2);                         // expect: expects 1 argument(s) but 2 were given
    x = f();                                 // expect: expects 1 argument(s) but 0 were given
    int arr[2];
    x = f(arr);                              // expect: argument 1 of 'f'
    x = nowhere(3);                          // expect: call to undeclared function 'nowhere'
    x = x(2);                                // expect: is not a function
    x = f;                                   // expect: used as a value
    return 0;
}
