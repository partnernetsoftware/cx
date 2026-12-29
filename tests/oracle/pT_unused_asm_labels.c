/* Declarations alone need neither storage nor a callable target. */
extern int unused_object __asm__("missing");
int unused(int) __asm__("missing_function");

int main(void) { return 0; }
