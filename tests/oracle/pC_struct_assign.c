#include <stdio.h>
struct S24{long a,b,c;};
struct S40{int x;long a,b,c;char t[8];};
struct W{int k;struct S24 s;struct S40 f;};
struct S24 g24;struct S40 g40;
static void p24(const char*n,const struct S24*s){printf("%s %ld %ld %ld\n",n,s->a,s->b,s->c);}
static void p40(const char*n,const struct S40*s){printf("%s %d %ld %ld %ld %s\n",n,s->x,s->a,s->b,s->c,s->t);}
int main(void){
  struct S24 a={1,2,3},b;struct S40 c={7,8,9,10,"seven"},d;
  b=a;p24("loc",&b);d=c;p40("loc",&d);
  struct S24*pa=&b;struct S40*pc=&d;
  a.a=11;*pa=a;p24("ptr",&b);
  c.c=99;*pc=c;p40("ptr",&d);
  struct S24 arr[3];struct S40 arr4[3];
  arr[1]=a;arr[2]=arr[1];arr[2].b=-5;p24("arr",&arr[2]);p24("arr1",&arr[1]);
  arr4[0]=c;arr4[2]=arr4[0];arr4[2].x=-1;p40("arr",&arr4[2]);
  struct W w;w.k=3;w.s=arr[2];w.f=arr4[2];p24("mem",&w.s);p40("mem",&w.f);
  struct W w2=w;w2.s.c=42;p24("mem2",&w2.s);p24("memorig",&w.s);
  g24=w2.s;g40=w.f;p24("glob",&g24);p40("glob",&g40);
  a=g24;p24("fromg",&a);
  return 0;}
