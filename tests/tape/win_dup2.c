#include <unistd.h>
int main(void) {
    int r = dup2(1, 1);
    return r == 1 ? 0 : 1;
}
