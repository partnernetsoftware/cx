/* Compound assignment and ++ / -- through global pointers to one- and two-byte integers. */
#include "gptr_base.h"
#define T signed char
#define N sc
#include "gptr_type.h"
#define T unsigned char
#define N uc
#include "gptr_type.h"
#define T short
#define N s
#include "gptr_type.h"
#define T unsigned short
#define N us
#include "gptr_type.h"
int main(void) { gp_run_sc(); gp_run_uc(); gp_run_s(); gp_run_us(); return 0; }
