/* A file-scope int counted down by g-- in a loop condition, then set through its address and counted again. */
int printf(const char*,...);
static int g;
static void setv(int *p, int v) { *p = v; }
int main(void) { int c = 0, d = 0; while (g--) { c++; if (c > 40) break; } setv(&g, 8); while (g--) { d++; if (d > 40) break; } printf("%d %d\n", c, d); return 0; }
