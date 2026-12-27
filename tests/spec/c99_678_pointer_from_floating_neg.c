// covers: C99-6.7.8
/* Negative C99-6.7.8 fixture: a floating constant is no initializer of a pointer. */
typedef int number;
static number *pointer = 1.5;
int main(void) { return pointer == 0; }
