#include <stdio.h>
struct N{unsigned char uc;signed char sc;unsigned short us;short ss;};
unsigned char gu=300;short gs=40000-65536;unsigned short gus=70001;struct N gn;
int main(void){
  unsigned char lu=260;signed char ls=-129+256;unsigned short lus=65536+7;
  printf("%d %d %d\n",lu,ls,lus);
  int w=1000;lu=w;ls=w-1100;lus=w*100;
  printf("%d %d %d\n",lu,ls,lus);
  printf("%d %d %d\n",gu,gs,gus);
  gu=w;gs=w*-30;gus=w*99;printf("%d %d %d\n",gu,gs,gus);
  struct N n={511,127,70000,32767};
  printf("%d %d %d %d\n",n.uc,n.sc,n.us,n.ss);
  n.uc=w;n.us=w*70;gn.uc=w+1;gn.ss=w*-20;
  printf("%d %d %d %d\n",n.uc,n.us,gn.uc,gn.ss);
  unsigned char c=100;c+=200;signed char d=100;d-=150;unsigned short e=65000;e+=1000;
  printf("%d %d %d\n",c,d,e);
  n.uc+=250;gn.ss+=10000;c*=3;n.us-=70000;
  printf("%d %d %d %d\n",n.uc,gn.ss,c,n.us);
  return 0;}
