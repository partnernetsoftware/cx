/* Negative fixture: typeof of a library function that no declaration describes names no parameters; a function
 * declared with it MUST be refused. */
static __typeof__(strlen) other;
static unsigned long other(const char *s) { return *s; }
int main(void) { return (int)other("four"); }
