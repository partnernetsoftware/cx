/* The same with the loader: in such a program Linux gives a function value the convention of the platform. */
#ifdef __linux__
#define WITH_LOADER
#endif
#include "pT_function_value_before_parameters.c"
