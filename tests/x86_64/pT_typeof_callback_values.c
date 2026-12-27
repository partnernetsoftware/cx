/* typeof of the void * that a callback returns, and of a cast to a callback type. */
int printf(const char *, ...);

typedef void *Next(char *);
typedef Next *Step;
typedef Step Again;
typedef void *(*Direct)(char *);

static void *after(char *x) { return x + 1; }

Step step = after;
Direct direct = after;

int main(void) {
    char text[] = "abc";
    void *raw = (void *)after;
    __typeof__(step(text)) one = step(text), pair[2] = {one, text};
    __typeof__(direct(text)) *at = &pair[0];
    __typeof__((Step)raw) cast = (Step)raw;
    __typeof__((Again)raw) again = (Again)raw;
    __typeof__((Direct)raw) plain = (Direct)raw;
    __typeof__((Next *)raw) star = (Next *)raw;
    __typeof__((Step *)raw) table = &step;
    printf("%s %s %s %d\n", (char *)one, (char *)*at, (char *)pair[1], (int)(sizeof pair / sizeof one));
    printf("%s %s %s\n", (char *)cast(text), (char *)again(text), (char *)plain(text));
    printf("%s %s\n", (char *)star(text), (char *)(*table)(text));
    return 0;
}
