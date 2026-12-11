// covers: C99-6.7.2.2
#include <stdio.h>
enum Limits { width = 3, count = width + 1, chosen = count - 2, };
struct Small { unsigned int bits : width; int a[count]; };
int main(void) {
    struct Small s = {7, {3, 5, 11, 17}};
    int result = -1;
    switch (s.a[0] - 1) {
      case count: result = 9; break;
      case chosen: result = s.a[chosen] + s.bits; break;
      default: break;
    }
    printf("%d %d\n", (int)(sizeof s.a / sizeof s.a[0]), result);
    return 0;
}
