// Feature: lambdas, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int apply(int v) { return v; }

int main() {
    int k = 1;
    int arr[3];
    auto not_captured = [](int x) { return x + k; };       // expect: use of undeclared identifier 'k'
    auto by_ref = [&k](int x) { return x + k; };           // expect: lambda capture by reference
    auto array_cap = [arr](int x) { return x; };           // expect: lambda can only capture scalar variables
    auto unknown_cap = [nope](int x) { return x; };        // expect: lambda captures undeclared variable 'nope'
    auto f = [](int x) { return x; };
    auto f = [](int x) { return x + 1; };                  // expect: redeclaration of 'f'
    int r = f(1, 2);                                       // expect: function 'f' expects 1 argument(s) but 2 were given
    r = apply(f);                                          // expect: lambda 'f' can only be called
    return 0;
}
