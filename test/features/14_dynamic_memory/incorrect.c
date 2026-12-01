// Feature: dynamic memory, rejected programs.
// Each marked line must give exactly the error named in its trailing comment.
int main(void) {
    int x = 5;
    char *s = malloc("ten");                 // expect: cannot pass char* where int is expected
    free(x);                                 // expect: cannot pass int where void* is expected
    int *p = (int *)x;                       // expect: cannot cast int to int*
    void *v = malloc(4);
    int y = *v;                              // expect: cannot dereference
    return 0;
}
