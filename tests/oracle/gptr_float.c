/* Compound assignment and ++ / -- through global pointers to float and double. */
#include "gptr_base.h"
#define T float
#define N f
#define FLT
#include "gptr_type.h"
#define T double
#define N d
#define FLT
#include "gptr_type.h"
int main(void) { gp_run_f(); gp_run_d(); return 0; }
