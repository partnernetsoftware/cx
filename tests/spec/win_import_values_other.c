/* The second file of tests/spec/win_import_values.c: the same addresses, in another order of use. */
typedef unsigned int u32;
int _putenv_s(const char *, const char *);
void _initterm(void (**)(void), void (**)(void));
int MultiByteToWideChar(u32, u32, const char *, int, unsigned short *, int);
u32 GetFileAttributesA(); /* without a prototype: the same address all the same */
int CreateProcessA(const char *, char *); /* with another prototype: one address for both types */

void *const other_values[4] = {(void *)GetFileAttributesA, (void *)MultiByteToWideChar, (void *)_initterm, (void *)_putenv_s};
void *other_value(int i) {
    void *p = (void *)_putenv_s;
    if (i == 2) p = (void *)_initterm;
    if (i == 1) p = (void *)MultiByteToWideChar;
    if (i == 0) p = (void *)GetFileAttributesA;
    if (i == 4) p = (void *)CreateProcessA;
    return p;
}
