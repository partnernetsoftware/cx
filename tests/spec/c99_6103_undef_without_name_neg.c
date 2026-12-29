// covers: C99-6.10.3
/* C99 6.10.3.5: an #undef names a macro; a comment is no name. */
#define V 1
#undef /* V */
int main(void) { return 0; }
