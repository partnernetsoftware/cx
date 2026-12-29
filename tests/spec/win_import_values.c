/* The addresses of functions that Windows and the C runtime have, taken by a program: called through a pointer with none to
 * ten arguments, held in static tables, equal in both files of the program, and passed to Windows, which calls them.
 * tests/spec/win_import_values_other.c is the second file.  Run by tools/check-win-host-calls.cx and tools/check-win-a64-run.cx. */
#include <stdio.h>
#include <string.h>

typedef unsigned int u32;
typedef void (*Start)(void);
u32 GetLastError(void);
void SetLastError(u32);
u32 GetFileAttributesA(const char *);
int MultiByteToWideChar(u32, u32, const char *, int, unsigned short *, int);
int WideCharToMultiByte(u32, u32, const unsigned short *, int, char *, int, const char *, int *);
int CreateProcessA(const char *, char *, void *, void *, int, u32, void *, const char *, void *, void *);
void *CreateThread(void *, unsigned long, u32 (*)(const char *), void *, u32, u32 *);
u32 WaitForSingleObject(void *, u32);
int GetExitCodeThread(void *, u32 *);
int CloseHandle(void *);
void _initterm(Start *, Start *);
int _initialize_narrow_environment(void);
int _putenv_s(const char *, const char *);
char *getenv(const char *);

extern void *const other_values[4];
void *other_value(int i);

static int bad, started;
static void same(const char *what, long got, long want) { if (got != want) { bad++; printf("%s: %ld, not %ld\n", what, got, want); } }
static void first(void) { started = started * 10 + 1; }
static void second(void) { started = started * 10 + 2; }

static void *const values[4] = {(void *)GetFileAttributesA, (void *)MultiByteToWideChar, (void *)_initterm, (void *)_putenv_s};
static struct { int tag; u32 (*get)(void); void (*set)(u32); } record = {7, GetLastError, SetLastError};
int (*to_bytes)(u32, u32, const unsigned short *, int, char *, int, const char *, int *) = WideCharToMultiByte;

int main(void) {
    unsigned short wide[16];
    char text[16];
    u32 code = 5;

    record.set(1234);
    same("static record", record.get(), 1234);
    same("the same thread error", GetLastError(), 1234);

    int (*to_wide)(u32, u32, const char *, int, unsigned short *, int) = MultiByteToWideChar;
    memset(wide, 1, sizeof wide);
    same("six arguments", to_wide(65001, 0, "abc", -1, wide, 16), 4);
    same("six arguments, text", wide[0] == 'a' && wide[2] == 'c' && !wide[3], 1);
    same("six arguments, by name", MultiByteToWideChar(65001, 0, "abc", -1, wide, 2), 0);
    memset(text, 1, sizeof text);
    same("eight arguments", to_bytes(65001, 0, wide, 2, text, 16, 0, 0), 2);
    same("eight arguments, text", text[0] == 'a' && text[1] == 'b' && text[2] == 1, 1);
    long block[13] = {104}, made[3] = {0};
    int (*process)(const char *, char *, void *, void *, int, u32, void *, const char *, void *, void *) = CreateProcessA;
    same("an address of the other file, where the type is another", other_value(4) == (void *)process, 1);
    same("ten arguments", process("no-such-program.exe", 0, 0, 0, 0, 0, 0, 0, block, made), 0);
    same("ten arguments, error", GetLastError(), 2);

    for (int i = 0; i < 4; i++) {
        same("a static table and one of the other file", values[i] == other_values[i], 1);
        same("a static table and an address of the other file", values[i] == other_value(i), 1);
        for (int k = 0; k < i; k++) same("two functions", values[i] == values[k], 0);
    }
    same("an address in an expression", (void *)GetFileAttributesA == values[0], 1);

    /* a pointer of a type with another result has the same value */
    void (*shape)(void) = (void (*)(void))_putenv_s;
    same("another type", (void *)shape == values[3], 1);
    same("C runtime", ((int (*)(const char *, const char *))values[3])("CX_IMPORT_VALUE", "set"), 0);
    same("C runtime, effect", getenv("CX_IMPORT_VALUE") && !strcmp(getenv("CX_IMPORT_VALUE"), "set"), 1);

    /* Windows calls the address of its own function, as the entry of a thread, with one argument */
    void *thread = CreateThread(0, 0, GetFileAttributesA, "no-such-file", 0, 0);
    same("a thread", thread != 0, 1);
    same("the end of the thread", WaitForSingleObject(thread, 10000), 0);
    same("its exit code", GetExitCodeThread(thread, &code), 1);
    same("the result of the callback", code == 0xffffffffu, 1);
    CloseHandle(thread);
    /* the C runtime gets the addresses of functions of this program through that of its own */
    Start list[3] = {first, 0, second};
    void (*run)(Start *, Start *) = _initterm;
    run(list, list + 3);
    same("functions of the program", started, 12);
    int (*long_name)(void) = _initialize_narrow_environment;
    same("a long name", long_name(), 0);

    puts(bad ? "WIN_IMPORT_VALUES FAIL" : "WIN_IMPORT_VALUES PASS");
    return bad != 0;
}
