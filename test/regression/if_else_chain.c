int main(void) {
    int i;
    for (i = -1; i < 4; i++) {
        if (i < 0) printf("neg\n");
        else if (i == 0) printf("zero\n");
        else if (i == 1) { printf("one\n"); }
        else if (i < 3) printf("small\n");
        else ;
        if (i) if (i > 2) printf("big\n"); else printf("notbig\n");
    }
    return 0;
}
