// covers: C99-6.5.2.2
/* invalid: both stars are written in the declarator of the object that is called */
static int next(int x) { return x + 1; }
int main(void) {
    int (*direct)(int) = next;
    int (**indirect)(int) = &direct;
    return indirect(1);
}
