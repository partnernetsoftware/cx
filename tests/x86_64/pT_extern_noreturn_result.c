/* `extern _Noreturn int f(int);` declares F: sizeof of a call has the result type. */
int printf(const char *, ...);

extern _Noreturn int stop(int);
extern inline _Noreturn void leave(int);

int main(void) {
    printf("%d\n", (int)sizeof stop(1));
    return 0;
}

int stop(int n) { for (;;) n++; }
void leave(int n) { for (;;) n++; }
