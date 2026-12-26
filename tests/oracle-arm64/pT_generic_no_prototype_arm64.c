/* A function without a prototype is compatible with a list only when the default promotions keep every parameter and the
 * list has no ellipsis (C11 6.7.6.3p15), at each level of the callbacks. */
int printf(const char *, ...);
static void row(const char *name, int a, int b, int c, int d) { printf("%s: %d %d %d %d\n", name, a, b, c, d); }
int main(void) {
    int (*none)() = 0, (*deep)(int (*)()) = 0;
    printf("%d %d\n", _Generic(none, int (*)(): 1, default: 0), _Generic(deep, int (*)(int (*)()): 1, default: 0));
    {
        int (*p)(void) = 0, (*q)(int (*)(void), int) = 0;
        row("void", _Generic(none, int (*)(void): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(void)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(int) = 0, (*q)(int (*)(int), int) = 0;
        row("int", _Generic(none, int (*)(int): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(int)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(double) = 0, (*q)(int (*)(double), int) = 0;
        row("double", _Generic(none, int (*)(double): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(double)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(int [3]) = 0, (*q)(int (*)(int [3]), int) = 0;
        row("int [3]", _Generic(none, int (*)(int [3]): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(int [3])): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(char *) = 0, (*q)(int (*)(char *), int) = 0;
        row("char *", _Generic(none, int (*)(char *): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(char *)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(int, int) = 0, (*q)(int (*)(int, int), int) = 0;
        row("int, int", _Generic(none, int (*)(int, int): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(int, int)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(float) = 0, (*q)(int (*)(float), int) = 0;
        row("float", _Generic(none, int (*)(float): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(float)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(char) = 0, (*q)(int (*)(char), int) = 0;
        row("char", _Generic(none, int (*)(char): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(char)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(unsigned short) = 0, (*q)(int (*)(unsigned short), int) = 0;
        row("unsigned short", _Generic(none, int (*)(unsigned short): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(unsigned short)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(_Bool) = 0, (*q)(int (*)(_Bool), int) = 0;
        row("_Bool", _Generic(none, int (*)(_Bool): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(_Bool)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(int, float) = 0, (*q)(int (*)(int, float), int) = 0;
        row("int, float", _Generic(none, int (*)(int, float): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(int, float)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(char, int) = 0, (*q)(int (*)(char, int), int) = 0;
        row("char, int", _Generic(none, int (*)(char, int): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(char, int)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(int, ...) = 0, (*q)(int (*)(int, ...), int) = 0;
        row("int, ...", _Generic(none, int (*)(int, ...): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(int, ...)): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    {
        int (*p)(int (*)(char)) = 0, (*q)(int (*)(int (*)(char)), int) = 0;
        row("int (*)(char)", _Generic(none, int (*)(int (*)(char)): 1, default: 0), _Generic(p, int (*)(): 1, default: 0),
            _Generic(deep, int (*)(int (*)(int (*)(char))): 1, default: 0), _Generic(q, int (*)(int (*)(), int): 1, default: 0));
    }
    return 0;
}
