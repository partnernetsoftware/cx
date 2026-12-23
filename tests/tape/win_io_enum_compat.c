/* Regression test: <io.h> on Windows must not predefine F_OK/W_OK/R_OK macros. */
#include <io.h>
enum { F_OK = 0, X_OK = 1, W_OK = 2, R_OK = 4 };
int main(void) { return !((F_OK == 0) && (X_OK == 1) && (W_OK == 2) && (R_OK == 4)); }
