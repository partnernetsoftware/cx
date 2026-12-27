/* Compound assignment and ++ / -- through global pointers to int and long. */
#include "gptr_base.h"
#ifdef _WIN32 /* the reference compiler has a four-byte long there, cx an eight-byte one */
#define LONG long long
#else
#define LONG long
#endif
#define T int
#define N i
#include "gptr_type.h"
#define T unsigned int
#define N u
#include "gptr_type.h"
#define T LONG
#define N l
#include "gptr_type.h"
#define T unsigned LONG
#define N ul
#include "gptr_type.h"
int main(void) { gp_run_i(); gp_run_u(); gp_run_l(); gp_run_ul(); return 0; }
