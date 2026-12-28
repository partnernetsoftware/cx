/* The functions of <dlfcn.h> are values like any other function: with and without &, in static objects, tables, records,
 * arguments and results, and called through each of them. */
#include <dlfcn.h>
#include <stdio.h>

typedef void *(*Open)(const char *, int);
typedef void *(*Find)(void *, const char *);
typedef int (*Close)(void *);
typedef char *(*Error)(void);
struct Loader { Open open; Find find; Close close; Error error; };

static const struct Loader fixed = {dlopen, &dlsym, dlclose, &dlerror};
static Find const finders[2] = {dlsym, &dlsym};
static void *const plain = (void *)dlsym;

static Find finder(void) { return &dlsym; }
static int missing(Find find, Error error, void *library) {
    error();
    void *found = find(library, "no_function_has_this_name");
    return !found && error() != 0 && error() == 0;
}

int main(void) {
    static Error error = &dlerror;
    struct Loader own = {&dlopen, dlsym, &dlclose, dlerror};
    void *library = own.open(0, RTLD_NOW);
    printf("%d %d\n", library != 0, fixed.open(0, RTLD_LAZY | RTLD_GLOBAL) != 0);
    printf("%d %d %d\n", finders[0] == finders[1], finder() == fixed.find, plain == (void *)own.find);
    printf("%d %d %d %d\n", missing(dlsym, dlerror, library), missing(fixed.find, error, library),
           missing(finder(), &dlerror, library), missing(finders[1], own.error, library));
    /* a static program of the reference compiler finds no function at all, so only that all agree is printed */
    printf("%d\n", dlsym(library, "malloc") == own.find(library, "malloc") && finder()(library, "malloc") == fixed.find(library, "malloc"));
    printf("%d %d\n", (*fixed.close)(library), dlclose(library));
#ifdef LOADER_CONSTANTS /* those of macOS; the values of another system differ */
    printf("%d %d %d %d %d %d %d\n", RTLD_LAZY, RTLD_NOW, RTLD_LOCAL, RTLD_GLOBAL, RTLD_NOLOAD, RTLD_NODELETE, RTLD_FIRST);
    printf("%ld %ld %ld %ld\n", (long)RTLD_NEXT, (long)RTLD_DEFAULT, (long)RTLD_SELF, (long)RTLD_MAIN_ONLY);
    printf("%d\n", dlsym(RTLD_DEFAULT, "malloc") != 0);
#endif
    return 0;
}
