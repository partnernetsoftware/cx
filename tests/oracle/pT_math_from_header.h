/* A header of the program that includes <math.h>. */
#ifndef PT_MATH_FROM_HEADER_H
#define PT_MATH_FROM_HEADER_H
#include <math.h>
static inline double length(double x, double y) { return hypot(x, y); }
#endif
