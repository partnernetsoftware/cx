// covers: C99-6.2.2
/* C99 6.7p3: a second declaration of an enumerator in one scope. */
enum { A, B };
enum { C, D, B };
int main(void) { return B - 2; }
