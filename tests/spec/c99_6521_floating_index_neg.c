// covers: C99-6.5.2.1
/* The index of a subscript has integer type (C99 6.5.2.1p1). */
int x[3];
int main(void) { return x[1.5]; }
