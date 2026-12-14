/* Negative control: wrong argument count in fixed-arity macro must be rejected. */
#define ADD2(a, b) ((a) + (b))
int main(void) {
    return ADD2(1, 2, 3);
}
