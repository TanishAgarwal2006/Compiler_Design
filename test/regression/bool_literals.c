// bool, true, false are int-valued 0/1
bool is_even(int n) { return n % 2 == 0; }
int main(void) {
    bool a = true, b = false;
    int sum = a + b + true;
    printf("%d %d %d\n", a, b, sum);
    printf("%d %d\n", is_even(4), is_even(7));
    bool c = 1;
    printf("%d\n", c);
    if (a && !b) printf("yes\n");
    b = !b;
    printf("%d\n", b);
    return 0;
}
