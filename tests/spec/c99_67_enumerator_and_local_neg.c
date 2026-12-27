// covers: C99-6.2.2
/* C99 6.7p3: the name of an enumerator has no linkage either. */
enum { A };
int main(void) { enum { B }; int B = 1; return A + B - 1; }
