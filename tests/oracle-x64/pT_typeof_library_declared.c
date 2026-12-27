/* typeof of library functions whose headers are included. */
#include <string.h>
#include <time.h>
int main(void){ __typeof__(strlen) *p = strlen; __typeof__((mktime)) *q = mktime; __typeof__(&strcmp) c = strcmp; return !(p("abc")==3 && q && c("a","a")==0); }