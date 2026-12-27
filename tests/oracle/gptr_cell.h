/* Every write form through one global pointer: the including file gives T (the element), N (a name for it), LINK (a
   name for the linkage), GDECL and LDECL (its declaration at file scope or in the function) and SETG (how a call
   sets it).  One output line per form of the left side: a hash of the values and the memory after each operator,
   for each way the pointer got its value. */
#define g GP_CAT(N, LINK)
#define base GP_CAT(gp_b, CAT_(N, LINK))
#define F(n) GP_CAT(GP_CAT(gp_f, n), CAT_(N, LINK))
#define CAT_(a, b) GP_CAT(a, b)

static T base[4];
GDECL
static T *F(get)(void) { return base; }
#ifndef BLOCK
static void F(set)(T *p) { g = p; }
#endif

#ifdef FLT
#define OPS_INT(L)
#else
#define OPS_INT(L) if (k == 8) r = (double)(L |= 3); if (k == 9) r = (double)(L &= 3); if (k == 10) r = (double)(L ^= 3); \
    if (k == 11) r = (double)(L <<= 3); if (k == 12) r = (double)(L >>= 3); if (k == 13) r = (double)(L %= 3);
#endif

#define FORM(n, L) static void F(n)(void) { \
    LDECL int i = gp_k[1]; gp_h = 2166136261u; (void)i; \
    for (int o = 0; o < 9; o++) for (int k = 0; k < 14; k++) { \
        double r = 0; T *alloc = 0; \
        for (int j = 0; j < 4; j++) base[j] = (T)(125 - 7 * j); \
        if (o == 0) { g = base; } \
        if (o == 1) { g = alloc = malloc(4 * sizeof *g); memcpy(g, base, sizeof base); } \
        if (o == 2) { SETG; } \
        if (o == 3) { g = 0; g = base; } \
        if (o == 4) { g = F(get)(); } \
        if (o == 5) { g = gp_k[0] ? 0 : base; } \
        if (o == 6) { g = base + 1; g--; } \
        if (o == 7) { T **pp = &g; *pp = base; } \
        if (o == 8) { g = (T *)(void *)base; } \
        T *from = g; \
        if (k == 0) r = (double)(L += 3); if (k == 1) r = (double)(L -= 3); \
        if (k == 2) r = (double)(L *= 3); if (k == 3) r = (double)(L /= 3); \
        if (k == 4) r = (double)(L)++; if (k == 5) r = (double)(L)--; \
        if (k == 6) r = (double)++(L); if (k == 7) r = (double)--(L); \
        OPS_INT(L) \
        gp_mix(&r, sizeof r); gp_mix(from, sizeof base); gp_h += (unsigned)(g - from); free(alloc); \
    } \
    printf("%s %s %s %08x\n", GP_STR(N), GP_STR(LINK), #n, gp_h); }

FORM(at_i, g[i])
FORM(at_1, g[1])
FORM(at_0, *g)
FORM(plus, *(g + 1))
FORM(plus_i, *(i + g))
FORM(group, *(g))
FORM(value, (*g))
FORM(sum, g[i + 1])
FORM(nested, g[gp_k[1]])
FORM(address, *&g[1])
FORM(step, *g++)
FORM(prestep, *++g)
FORM(poststep, *(g++))
FORM(assigned, *(g += 1))
FORM(chosen, *(i ? g : base))

static void F(all)(void) {
    F(at_i)(); F(at_1)(); F(at_0)(); F(plus)(); F(plus_i)(); F(group)(); F(value)(); F(sum)(); F(nested)();
    F(address)(); F(step)(); F(prestep)(); F(poststep)(); F(assigned)(); F(chosen)();
}
#undef g
#undef base
#undef F
#undef CAT_
#undef OPS_INT
#undef FORM
#undef GDECL
#undef LDECL
#undef SETG
#undef LINK
#undef BLOCK
