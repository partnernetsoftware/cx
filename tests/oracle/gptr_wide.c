/* Compound assignment and ++ / -- through global pointers to int and long. */
#include "gptr_base.h"
#define T int
#define N i
#include "gptr_type.h"
#define T unsigned int
#define N u
#include "gptr_type.h"
#define T long
#define N l
#include "gptr_type.h"
#define T unsigned long
#define N ul
#include "gptr_type.h"
int main(void) { gp_run_i(); gp_run_u(); gp_run_l(); gp_run_ul(); return 0; }
