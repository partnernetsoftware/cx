#define LOCATION() __FILE__, __LINE__
#define ALIAS LOCATION
#define LINE_ARG(x) (x)
#define STRINGIFY(x) #x
#if !defined(__FILE__) || __LINE__ != 5
#error invalid predefined location
#endif

int printf(const char *, ...);
int main(void) {
    printf("%s:%d\n", LOCATION());
    printf("%s:%d\n", ALIAS());
    printf("%s %d %d\n", STRINGIFY(__LINE__), LINE_ARG(
        __LINE__), __LINE__);
    return 0;
}
