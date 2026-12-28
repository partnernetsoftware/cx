/* 20 sub-page records, 81600 bytes of copies and 96 bytes of pointer slots. */
typedef struct { unsigned char data[4080]; } S;
static S x[20];
static int verify(S a,S b,S c,S d,S e,S f,S g,S h,S i,S j,
                  S k,S l,S m,S n,S o,S p,S q,S r,S s,S t) {
    S *args[20];
    args[0]=&a; args[1]=&b; args[2]=&c; args[3]=&d; args[4]=&e;
    args[5]=&f; args[6]=&g; args[7]=&h; args[8]=&i; args[9]=&j;
    args[10]=&k; args[11]=&l; args[12]=&m; args[13]=&n; args[14]=&o;
    args[15]=&p; args[16]=&q; args[17]=&r; args[18]=&s; args[19]=&t;
    for (int u=0;u<20;u++) {
        for (int v=0;v<4080;v++) if (args[u]->data[v]!=((u+v)&127)) return u+1;
        args[u]->data[0]=99;
    }
    return 0;
}
static int (*volatile fn)(S,S,S,S,S,S,S,S,S,S,S,S,S,S,S,S,S,S,S,S)=verify;
static int dive(int n) {
    volatile unsigned char pad[1024];
    pad[0]=17; pad[1023]=29;
    int r=n ? dive(n-1) : fn(x[0],x[1],x[2],x[3],x[4],x[5],x[6],x[7],x[8],x[9],
                              x[10],x[11],x[12],x[13],x[14],x[15],x[16],x[17],x[18],x[19]);
    return pad[0]!=17 || pad[1023]!=29 ? 21 : r;
}
int main(int argc,char **argv) {
    for (int u=0;u<20;u++) for (int v=0;v<4080;v++) x[u].data[v]=(u+v)&127;
    int r=dive(96+argc);
    if (r) return r;
    for (int u=0;u<20;u++) if (x[u].data[0]!=u) return 22;
    return 0;
}
