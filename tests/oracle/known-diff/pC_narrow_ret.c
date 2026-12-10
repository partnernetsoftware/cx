#include <stdio.h>
static unsigned char ruc(int x){return x;}
static signed char rsc(int x){return (signed char)(x & 0x7f) - 1;}
static unsigned short rus(long x){return x;}
static short rss(int x){return (short)(x & 0x7fff);}
static unsigned char ruc_sum(unsigned char a,unsigned char b){return a+b;}
int main(void){
  printf("%d\n",(int)ruc(300));
  printf("%d\n",(int)rsc(0));
  printf("%d\n",(int)rus(70000L));
  printf("%d\n",(int)rss(0x18001));
  printf("%d\n",(int)ruc_sum(200,100));
  int t=ruc(511)+rus(65537L);
  printf("%d\n",t);
  return 0;}
