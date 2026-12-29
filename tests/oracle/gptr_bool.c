/* Compound assignment and ++ / -- through global pointers to _Bool: every store is 0 or 1. */
#include "gptr_base.h"
#define T _Bool
#define N b
#include "gptr_type.h"
int main(void) { gp_run_b(); return 0; }
