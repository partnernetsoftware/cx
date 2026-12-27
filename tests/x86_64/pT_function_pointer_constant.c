/* An integer constant initializes a file-scope function pointer, and a pointer to one. */
int printf(const char *, ...);

typedef void Handler(int);
typedef Handler *Hook;
typedef int (*Direct)(int);

static int more(int x) { return x + 1; }

Hook ignore = (Hook)1, unset = 0;
static Hook failed = (Hook)-1;
Direct direct = (Direct)1, called = more;
extern Direct later;
Direct later = (Direct)-1;
Hook *list = 0, *first = &ignore;

int main(void) {
    printf("%d %d %d\n", ignore == (Hook)1, unset == 0, failed == (Hook)-1);
    printf("%d %d %d\n", direct == (Direct)1, called(4), later == (Direct)-1);
    printf("%d %d\n", list == 0, *first == (Hook)1);
    return 0;
}
