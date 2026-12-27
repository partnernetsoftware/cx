/* A comment or a continued line is a blank anywhere in a directive. */
int printf(const char *, ...);

#define V 1
#undef /* c */ V
#ifdef V
#error V
#endif
#define/**/V 2
#undef/**/V
#ifdef V
#error V
#endif
#define /* two
lines */ V 3
int line_a = __LINE__;
#undef \
  V /* rest
of it */
int line_b = __LINE__;
#ifdef V
#error V
#endif
#define V 4 // tail
# /* c */ define /* c */ ADD(/* first */ a /* a */, /* second */ b /* b */) ((a) + (b))
#define JOIN(/* two
lines */ x, \
  y) x##y
#define COUNT(/* any */ ...) (int)(sizeof((int[]){__VA_ARGS__}) / sizeof(int))
#pragma /* c */ push_macro /* c */ ( /* c */ "V")
#undef V
#define V 9
int inner = V;
#pragma pop_macro("V") /* two
lines */
int line_c = __LINE__;

#if !__STDC_HOSTED__ || __STDC_HOSTED__ != 1 || !defined __STDC_HOSTED__
#error hosted
#endif
int hosted = __STDC_HOSTED__;

int main(void) {
    int xy = 5;
    printf("%d %d %d %d %d %d %d %d %d\n", V, inner, ADD(3, 4), JOIN(x, y), COUNT(1, 2, 3), line_a, line_b, line_c, hosted);
    return 0;
}
