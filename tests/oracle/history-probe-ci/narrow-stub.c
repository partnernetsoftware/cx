/* Intentionally return all 64 bits. The caller observes the same register
 * through each narrow ABI signature; no optimizer sees the body in host C. */
static unsigned long long history_identity(unsigned long long bits) { return bits; }

void *history_return_entry(void) { return (void *)history_identity; }
