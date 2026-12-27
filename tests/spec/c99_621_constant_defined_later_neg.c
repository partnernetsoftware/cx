// covers: C99-6.2.1
/* The scope of an enumeration constant begins after its enumerator, that of a macro after its #define. */
int main(void) { return LATER; }
enum { LATER = 7 };
