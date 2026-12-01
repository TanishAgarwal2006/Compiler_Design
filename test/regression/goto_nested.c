int main(void) {
    int i, j, found = 0;
    for (i = 0; i < 5; i++)
        for (j = 0; j < 5; j++)
            if (i * j == 6) { found = i * 10 + j; goto done; }
done:
    printf("%d\n", found);
    i = 0;
top:
    if (i >= 3) goto end;
    printf("i=%d\n", i);
    i++;
    goto top;
end:
    printf("end\n");
    return 0;
}
