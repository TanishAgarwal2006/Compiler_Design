int main(void) {
    int i = 0, sum = 0;
top:
    if (i >= 5) goto done;
    sum += i;
    i++;
    goto top;
done:
    printf("sum=%d\n", sum);
    for (i = 0; i < 3; i++) {
        int j = 0;
inner:
        if (j == 2) continue;
        j++;
        printf("%d%d ", i, j);
        goto inner;
    }
    printf("\n");
    goto end;
    printf("skipped\n");
end:
    ;
    return 0;
}
