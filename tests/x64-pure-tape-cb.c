/* Non-dynamic-loader pure Tape callback unit (no dlopen/dlsym/LoadLibrary):
 * on Linux x86_64 stays in native Tape icall ABI; on Windows/Darwin x86_64
 * exercises unconditional __cxms/__cxsvs round-trip on pure Tape pointers. */
typedef int (*binop_fn)(int, int);

struct TapeOps {
    binop_fn add;
    binop_fn mul;
};

static int tape_add(int a, int b) { return a + b; }
static int tape_mul(int a, int b) { return a * b; }
static int apply_cb(binop_fn fn, int a, int b) { return fn(a, b); }

static int level2_ops(const struct TapeOps *ops) {
    return ops->add(19, 23) == 42 && ops->mul(6, 7) == 42 ? 0 : 1;
}

static int level1_ops(const struct TapeOps *ops) {
    return level2_ops(ops);
}

int main(void) {
    struct TapeOps ops;
    ops.add = tape_add;
    ops.mul = tape_mul;
    if (ops.add(10, 32) != 42) return 2;
    if (level1_ops(&ops) != 0) return 3;
    if (apply_cb(tape_add, 19, 23) != 42) return 4;
    return 0;
}
