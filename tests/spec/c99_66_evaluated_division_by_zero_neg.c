/* The right operand of 1 && is evaluated: this is no constant expression. */
static int value = 1 && 1 / 0;
int main(void) { return value; }
