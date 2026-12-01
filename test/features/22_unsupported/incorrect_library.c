// Feature: unsupported, rejected programs: library functions and streams that do not exist here.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int x = 0;
    int n = strlen("abc");                   // expect: call to undeclared function 'strlen'
    FILE *f = fopen("data.txt", "r");        // expect: call to undeclared function 'fopen'
    cin >> x;                                // expect: use of undeclared identifier 'cin'
    return n + x;
}
