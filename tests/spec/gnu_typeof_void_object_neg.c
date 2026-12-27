/* An object has no type void, with __typeof__ as with the word. */
void f(void);
__typeof__(f()) x;
int main(void) { return 0; }
