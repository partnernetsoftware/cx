/* The second element of an array could not have the alignment of its type. */
typedef int T __attribute__((aligned(16)));
T a[2];
int main(void) { return a[1]; }
