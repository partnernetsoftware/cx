// covers: C99-6.7.8
#include <stdio.h>
int main(void){int a[]={[4]=9,[1]=4,5};printf("%d %d %d %d\n",(int)(sizeof a/sizeof *a),a[0],a[2],a[4]);return 0;}
