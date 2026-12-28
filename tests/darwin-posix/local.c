static int faccessat(int n) { return n + 1; }
static long getdirentries64(long n) { return n - 1; }

int main(void) { return getdirentries64(faccessat(23)) != 23; }
