__declspec(dllexport) int CxTestAbi20(
    int i0, double d0, int i1, float f1, void *p2, double d2, int i3, float f3,
    int i4, double d4, int i5, double d5, int i6, float f6, int i7, double d7,
    int i8, double d8, int i9, double d9) {
    int *out = (int *)p2;
    out[0]=i0; out[1]=(int)d0; out[2]=i1; out[3]=(int)f1; out[4]=i3; out[5]=(int)d2;
    out[6]=(int)f3; out[7]=i4; out[8]=(int)d4; out[9]=i5; out[10]=(int)d5; out[11]=i6;
    out[12]=(int)f6; out[13]=i7; out[14]=(int)d7; out[15]=i8; out[16]=(int)d8; out[17]=i9; out[18]=(int)d9;
    int sum = 0;
    for (int k = 0; k < 19; k++) sum += (k + 1) * out[k];
    return sum;
}
