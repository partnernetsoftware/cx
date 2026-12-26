/* This assertion is false: && binds looser than ==. */
_Static_assert((3 == 3 && 5 == 1), "false");
int main(void) { return 0; }
