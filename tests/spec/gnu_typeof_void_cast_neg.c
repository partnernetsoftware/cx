/* A cast to void has no value (C99 6.3.2.2), also where its type is __typeof__ of a call without one. */
void f(void);
int main(void) { return (__typeof__(f()))1; }
