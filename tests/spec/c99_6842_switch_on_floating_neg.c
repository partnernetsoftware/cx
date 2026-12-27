// covers: C99-6.8.4.2
/* The controlling expression of switch has integer type (C99 6.8.4.2p1). */
int main(void) { double d = 1; switch (d) { default: return 0; } }
