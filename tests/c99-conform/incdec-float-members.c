// covers: C99-6.5.2.4 C99-6.5.3
#include <stdio.h>
struct Values { float f; double d; };
int main(void) {
    struct Values v = {1.25f, 8.5};
    struct Values *p = &v;
    float f0 = p->f++;
    float f1 = --p->f;
    double d0 = p->d--;
    double d1 = ++p->d;
    printf("%.2f %.2f %.2f %.2f; %.2f %.2f\n", f0, f1, d0, d1, v.f, v.d);
    return 0;
}
