/* strtof declared by the program returns a float and leaves the memory of its caller alone. */
int printf(const char *, ...);
float strtof(const char *, char **);

static float twice(float (*convert)(const char *, char **), const char *s) {
    char *end;
    float once = convert(s, &end);
    return once + convert(s, 0);
}

static float next(const char **s) {
    int before[6] = {1, 2, 3, 4, 5, 6};
    char *end;
    float value = strtof(*s, &end);
    for (int i = 0; i < 6; i++)
        if (before[i] != i + 1) printf("changed %d\n", i);
    *s = end;
    return value;
}

int main(void) {
    int k = 5;
    const char *list = "1.5 -2.25e1 0x1p-3 16777217 1e-46 rest";
    float a = strtof("1", 0);
    printf("%d %g %d\n", k, a, (int)sizeof strtof("1", 0));
    printf("%d %g %g %g\n", 7, strtof("1", 0), strtof("2", 0), strtof("3", 0));
    printf("%d %.9g %.9g\n", 8, strtof("0.1", 0), strtof("0.1", 0) * 2.0);
    for (int i = 0; i < 5; i++) printf("%.9g\n", next(&list));
    printf("[%s]\n", list);
    float (*p)(const char *, char **) = strtof;
    printf("%g %g %d\n", p("4.5", 0), twice(p, "0.75"), k);
    printf("%g\n", twice(strtof, "-8"));
    return 0;
}
