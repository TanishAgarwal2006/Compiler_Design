int main(int argc, char *argv[]) {
    int i, sum = 0;
    printf("argc=%d\n", argc - 1);
    for (i = 1; i < argc; i++) {
        sum += atoi(argv[i]);
        printf("%s:%c ", argv[i], argv[i][0]);
    }
    printf("\nsum=%d\n", sum);
    return 0;
}
