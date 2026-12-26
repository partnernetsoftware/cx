// covers: C99-6.7.8
/* Negative C99-6.7.8 fixture: a floating constant is no address and MUST be refused for a pointer. */
int (*row)[3] = 1.5;

int main(void) { return row != 0; }
