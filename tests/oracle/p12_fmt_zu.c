#include <stdio.h>
#include <stddef.h>
int main(void){size_t a=0,b=4096,c=(size_t)1<<40;char buf[96];snprintf(buf,sizeof buf,"%zu|%zu|%zu|%zx",a,b,c,b);puts(buf);printf("%zu %zu\n",sizeof(int),sizeof(long));return 0;}
