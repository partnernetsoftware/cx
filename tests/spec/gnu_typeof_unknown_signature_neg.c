/* Negative fixture: a pointer to a library function whose parameters the compiler does not know would not convert its
 * arguments; it MUST be refused. */
int main(void) {
    __typeof__(mktime) *make = mktime;
    return make(0) == 0;
}
