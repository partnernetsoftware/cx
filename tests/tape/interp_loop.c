/* cxawk evaluator shape: tagged values, small helpers and recursive dispatch.
 * Reduced to 120k iterations for the untargeted observation lane. */
#include <stdio.h>
#include <stdlib.h>

typedef struct str { long ref; long len; char s[16]; } str;
typedef struct { int t; double n; str *s; } val;
enum { V_NONE, V_NUM, V_STR };
typedef struct node { int op; struct node *a, *b; double k; int var; } node;
enum { N_CONST, N_VAR, N_ADD, N_LT, N_ASSIGN, N_SEQ, N_INC };

static val g_vars[8];

static void v_init(val *v) { v->t = V_NONE; v->n = 0; v->s = 0; }
static void s_unref(str *s) { if (s && --s->ref == 0) free(s); }
static void v_free(val *v) { if (v->t == V_STR) s_unref(v->s); v->t = V_NONE; }
static void v_set_num(val *v, double d) { v_free(v); v->t = V_NUM; v->n = d; }
static double v_num(const val *v) { return v->t == V_NUM ? v->n : 0; }
static void v_copy(val *dst, const val *src) { v_free(dst); *dst = *src; if (dst->t == V_STR) dst->s->ref++; }

static void eval(node *n, val *out) {
    val x, y;
    switch (n->op) {
    case N_CONST: v_set_num(out, n->k); return;
    case N_VAR: v_copy(out, &g_vars[n->var]); return;
    case N_ADD: v_init(&x); v_init(&y); eval(n->a, &x); eval(n->b, &y); v_set_num(out, v_num(&x) + v_num(&y)); v_free(&x); v_free(&y); return;
    case N_LT: v_init(&x); v_init(&y); eval(n->a, &x); eval(n->b, &y); v_set_num(out, v_num(&x) < v_num(&y)); v_free(&x); v_free(&y); return;
    case N_ASSIGN: v_init(&x); eval(n->b, &x); v_copy(&g_vars[n->var], &x); v_copy(out, &x); v_free(&x); return;
    case N_INC: v_set_num(&g_vars[n->var], v_num(&g_vars[n->var]) + 1); v_copy(out, &g_vars[n->var]); return;
    default: v_init(&x); eval(n->a, &x); v_free(&x); eval(n->b, out); return;
    }
}

static node *mk(int op, node *a, node *b, double k, int var) {
    node *n = (node *)calloc(1, sizeof(node));
    n->op = op; n->a = a; n->b = b; n->k = k; n->var = var;
    return n;
}

int main(void) {
    node *cond = mk(N_LT, mk(N_VAR, 0, 0, 0, 0), mk(N_CONST, 0, 0, 120000, 0), 0, 0);
    node *body = mk(N_ASSIGN, 0, mk(N_ADD, mk(N_VAR, 0, 0, 0, 1), mk(N_VAR, 0, 0, 0, 0), 0, 0), 0, 1);
    node *step = mk(N_INC, 0, 0, 0, 0);
    val r;
    int i;
    for (i = 0; i < 8; i++) v_init(&g_vars[i]);
    v_init(&r);
    for (;;) {
        eval(cond, &r);
        if (!v_num(&r)) break;
        eval(body, &r);
        eval(step, &r);
    }
    printf("%.0f\n", v_num(&g_vars[1]));
    return 0;
}
