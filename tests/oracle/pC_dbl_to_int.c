#include <stdio.h>
static volatile double v[6]={-1.0,-2.5,3.99,255.0,-0.75,1e9};
int main(void){
  int i;
  for(i=0;i<6;i++){int s=(int)v[i];long l=(long)v[i];printf("%d %ld\n",s,l);}
  unsigned u1=(unsigned)v[2],u2=(unsigned)v[3],u3=(unsigned)v[5];
  printf("%u %u %u\n",u1,u2,u3);
  unsigned char c=(unsigned char)v[3];signed char sc=(signed char)v[1];
  printf("%d %d\n",c,sc);
  unsigned long ul=(unsigned long)v[5];
  printf("%lu\n",ul);
  return 0;}
