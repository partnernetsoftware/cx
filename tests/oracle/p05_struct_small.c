#include <stdio.h>
typedef struct {int a; double d;} M; typedef struct {float x,y;} F2; typedef struct {char c; short s; int i;} P;
static M mm(int a,double d){M r={a,d};return r;} static F2 ff(F2 v){v.x+=1;v.y*=2;return v;} static int pp(P p){return p.c+p.s+p.i;}
int main(void){M m=mm(3,1.5);F2 f={1.5f,2.5f};f=ff(f);P p={1,2,3};printf("%d %.2f %.2f %.2f %d\n",m.a,m.d,f.x,f.y,pp(p));return 0;}
