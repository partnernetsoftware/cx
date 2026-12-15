/* expected: getcwd links on every POSIX target */
#include <unistd.h>
int main(void) { char b[256]; return getcwd(b, sizeof b) ? 0 : 1; }
