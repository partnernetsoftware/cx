/* Second unit of tests/tape-foreign-stack/leafaddr.c: a static initializer naming leafv. */
typedef int (*fn)(int);
int leafv(int x);
const fn unit2_ptr = leafv;
