// covers: C99-6.2.5
/* C99 6.7p7: the type of an object is complete at the end of its declarator; void never is, by a typedef too. */
typedef void V;
typedef V W;
static W value;
int main(void) { return 0; }
