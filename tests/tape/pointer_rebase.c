#include <stdio.h>

static const char *words[] = {"alpha", 0, "prefix" + 3, "alpha", [7] = "omega"};
static struct Row { const char *key; unsigned long long value; const char *text; } rows[] = {
    {"one", 0x1122334455667788ULL, "red"}, {"two", 7, "green" + 1}
};
static int ready;
__attribute__((constructor)) static void init(void) {
    ready = words[0][0] == 'a' && rows[1].key[0] == 't';
}
static const char *next(void) {
    static const char *local[] = {"blue", "pink"};
    const char *s = local[0];
    local[0] = local[1];
    return s;
}
int main(void) {
    const char *first = next();
    words[1] = rows[0].text;
    printf("%d %s %s %s %s %d %s %s %d %s %s\n", ready, words[0], words[1], words[2],
           words[3], words[5] == 0, words[7], rows[1].text,
           rows[0].value == 0x1122334455667788ULL, first, next());
    return 0;
}
