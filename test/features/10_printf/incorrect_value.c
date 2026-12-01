// Feature: printf, rejected program: the result of printf cannot be used as a value.
int main(void) {
    int r = printf("hi\n");                  // expect: unsupported feature: using the value returned by printf
    return r;
}
