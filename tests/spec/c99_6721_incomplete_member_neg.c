// covers: C99-6.7.2.1
/* A member of a type that is still incomplete MUST be refused, also with a typedef of that type before. */
struct Later;
typedef struct Later Later;
typedef struct { Later member; int id; } Holder;
struct Later { long long a, b; };
int main(void) { return (int)sizeof(Holder) == 0; }
