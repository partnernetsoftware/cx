/* The old value of n++ / n-- on an int filled through its address (sscanf, a helper, memcpy), over a dirty stack. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static void __attribute__((noinline)) junk(int k){volatile unsigned char b[600];for(int i=0;i<600;i++)b[i]=(unsigned char)(k+i*7+1);(void)b[0];}
static void __attribute__((noinline)) get(int*p,int v){*p=v;}
static int __attribute__((noinline)) a(void){int n;sscanf("3","%d",&n);int c=0;while(n--){if(++c>20)break;}return c;}
static int __attribute__((noinline)) b(void){int n;get(&n,3);int c=0;for(;n--;){if(++c>20)break;}return c;}
static int __attribute__((noinline)) c(void){int n;get(&n,0);if(n++)return 1;return 2;}
static int __attribute__((noinline)) d(void){int t;sscanf("2","%d",&t);int c=0;while(t-->0){if(++c>20)break;}return c;}
static long __attribute__((noinline)) e(void){int i;get(&i,1);int v[4]={10,20,30,40};return v[i++];}
static int __attribute__((noinline)) f(void){int len;unsigned char h[4]={4,0,0,0};memcpy(&len,h,4);int c=0;while(len--){if(++c>20)break;}return c;}
static int __attribute__((noinline)) g(void){int x,y;sscanf("2 3","%d %d",&x,&y);int r=0;while(x--){int k=y;while(k--)if(++r>50)return r;}return r;}
int main(void){junk(1);printf("a%d ",a());junk(9);printf("b%d ",b());junk(3);printf("c%d ",c());junk(5);printf("d%d ",d());junk(7);printf("e%ld ",e());junk(11);printf("f%d ",f());junk(13);printf("g%d\n",g());return 0;}
