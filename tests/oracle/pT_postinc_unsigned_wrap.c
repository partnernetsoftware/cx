/* An unsigned that wraps through 0 with no address taken: the old value of n++ / n-- must stay 32 bits wide. */
#include <stdio.h>
int main(void){unsigned m=0;long long y;m--;y=m--;printf("%lld ",y);unsigned k=4294967295u;k++;printf("%d ",k++?1:2);unsigned h=4294967295u;h+=1;printf("%d ",h++?1:2);unsigned c=0;int n=0;c--;c++;while(c--){if(++n>9)break;}printf("%d ",n);unsigned p=4294967290u;int q=0;while(p++){if(++q>20)break;}printf("%d ",q);unsigned z=0;z--;printf("%d ",z--==4294967295u);unsigned r=0;r--;printf("%d\n",(r-->5)?1:2);return 0;}
