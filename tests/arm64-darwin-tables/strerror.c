/* expected: strerror links on every target */
#include <string.h>
int main(void) { return strerror(2) ? 0 : 1; }
