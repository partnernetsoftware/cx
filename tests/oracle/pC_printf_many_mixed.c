#include <stdio.h>
int main(void){
  char c=-3;short s=-1234;int i=-56789;long l=-1234567890123L;unsigned char uc=250;unsigned short us=65000;unsigned u=4000000000u;unsigned long ul=18000000000000000000ul;long long ll=-9;
  printf("%d %d %d %ld %d %d %u %lu %lld\n",c,s,i,l,uc,us,u,ul,ll);
  printf("%d|%ld|%d|%ld|%d|%ld|%d|%ld|%d|%ld|%s\n",1,2L,3,4L,5,6L,7,8L,9,10L,"end");
  printf("%hhd %hd %d %ld %lld %hhu %hu %u %lu %llu %x %lx\n",(signed char)c,(short)s,i,l,ll,uc,us,u,ul,(unsigned long long)ul,u,ul);
  printf("%s %d %s %ld %s %d %s %ld %s %d\n","a",1,"b",2L,"c",3,"d",4L,"e",5);
  return 0;}
