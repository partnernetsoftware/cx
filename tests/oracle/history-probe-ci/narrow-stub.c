/* Return the supplied 64-bit register unchanged. The caller constructs
 * ABI-valid bits for each signature and cannot see this body in host C. */
static unsigned long long history_identity(unsigned long long bits) { return bits; }

void *history_return_entry(void) { return (void *)history_identity; }
