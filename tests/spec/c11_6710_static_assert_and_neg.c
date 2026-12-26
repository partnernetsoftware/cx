/* This assertion is false: && binds looser than ==. */
_Static_assert(2 == 1 && 0 == 0, "false");
int main(void) { return 0; }
