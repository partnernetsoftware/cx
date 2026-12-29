/* The spelling of a name is that of the source: a universal character name and UTF-8. */
#define JOIN(a, b) a##b
int JOIN(caf, \u00e9) = 1;
int na\u00efve = __LINE__, größe = 2;
