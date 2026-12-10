#include <stdio.h>
int main(void){unsigned long long u=1ULL<<63;long long n=-7;int m=-7;unsigned v=0x80000000u;
printf("%llu %lld %lld %d %d %u %lld %d %llu\n",u>>63,n/2,n%3,m/2,m%3,v>>31,(long long)(int)v,(int)(unsigned char)-1,(unsigned long long)(long long)m);return 0;}
