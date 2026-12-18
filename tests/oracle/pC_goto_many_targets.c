#include <stdio.h>

/* More than 64 gotos (and label addresses) in one function, and more than
   32 labels: every jump must reach its label. Legacy x64 dropped the 65th
   goto silently (its jump fell through) on v0.5.137 and earlier. */
static int many_gotos(int k) {
    if (k == 0) goto hit;
    if (k == 1) goto hit;
    if (k == 2) goto hit;
    if (k == 3) goto hit;
    if (k == 4) goto hit;
    if (k == 5) goto hit;
    if (k == 6) goto hit;
    if (k == 7) goto hit;
    if (k == 8) goto hit;
    if (k == 9) goto hit;
    if (k == 10) goto hit;
    if (k == 11) goto hit;
    if (k == 12) goto hit;
    if (k == 13) goto hit;
    if (k == 14) goto hit;
    if (k == 15) goto hit;
    if (k == 16) goto hit;
    if (k == 17) goto hit;
    if (k == 18) goto hit;
    if (k == 19) goto hit;
    if (k == 20) goto hit;
    if (k == 21) goto hit;
    if (k == 22) goto hit;
    if (k == 23) goto hit;
    if (k == 24) goto hit;
    if (k == 25) goto hit;
    if (k == 26) goto hit;
    if (k == 27) goto hit;
    if (k == 28) goto hit;
    if (k == 29) goto hit;
    if (k == 30) goto hit;
    if (k == 31) goto hit;
    if (k == 32) goto hit;
    if (k == 33) goto hit;
    if (k == 34) goto hit;
    if (k == 35) goto hit;
    if (k == 36) goto hit;
    if (k == 37) goto hit;
    if (k == 38) goto hit;
    if (k == 39) goto hit;
    if (k == 40) goto hit;
    if (k == 41) goto hit;
    if (k == 42) goto hit;
    if (k == 43) goto hit;
    if (k == 44) goto hit;
    if (k == 45) goto hit;
    if (k == 46) goto hit;
    if (k == 47) goto hit;
    if (k == 48) goto hit;
    if (k == 49) goto hit;
    if (k == 50) goto hit;
    if (k == 51) goto hit;
    if (k == 52) goto hit;
    if (k == 53) goto hit;
    if (k == 54) goto hit;
    if (k == 55) goto hit;
    if (k == 56) goto hit;
    if (k == 57) goto hit;
    if (k == 58) goto hit;
    if (k == 59) goto hit;
    if (k == 60) goto hit;
    if (k == 61) goto hit;
    if (k == 62) goto hit;
    if (k == 63) goto hit;
    if (k == 64) goto hit;
    if (k == 65) goto hit;
    if (k == 66) goto hit;
    if (k == 67) goto hit;
    if (k == 68) goto hit;
    if (k == 69) goto hit;
    if (k == 70) goto hit;
    if (k == 71) goto hit;
    if (k == 72) goto hit;
    if (k == 73) goto hit;
    if (k == 74) goto hit;
    if (k == 75) goto hit;
    if (k == 76) goto hit;
    if (k == 77) goto hit;
    if (k == 78) goto hit;
    if (k == 79) goto hit;
    return -1;
hit:
    return k * 2;
}

static int many_labels(int k) {
    int acc = 0;
    if (k == 0) goto L0;
    if (k == 1) goto L1;
    if (k == 2) goto L2;
    if (k == 3) goto L3;
    if (k == 4) goto L4;
    if (k == 5) goto L5;
    if (k == 6) goto L6;
    if (k == 7) goto L7;
    if (k == 8) goto L8;
    if (k == 9) goto L9;
    if (k == 10) goto L10;
    if (k == 11) goto L11;
    if (k == 12) goto L12;
    if (k == 13) goto L13;
    if (k == 14) goto L14;
    if (k == 15) goto L15;
    if (k == 16) goto L16;
    if (k == 17) goto L17;
    if (k == 18) goto L18;
    if (k == 19) goto L19;
    if (k == 20) goto L20;
    if (k == 21) goto L21;
    if (k == 22) goto L22;
    if (k == 23) goto L23;
    if (k == 24) goto L24;
    if (k == 25) goto L25;
    if (k == 26) goto L26;
    if (k == 27) goto L27;
    if (k == 28) goto L28;
    if (k == 29) goto L29;
    if (k == 30) goto L30;
    if (k == 31) goto L31;
    if (k == 32) goto L32;
    if (k == 33) goto L33;
    if (k == 34) goto L34;
    if (k == 35) goto L35;
    if (k == 36) goto L36;
    if (k == 37) goto L37;
    if (k == 38) goto L38;
    if (k == 39) goto L39;
    goto done;
L0:
    acc += 1;
    goto done;
L1:
    acc += 2;
    goto done;
L2:
    acc += 3;
    goto done;
L3:
    acc += 4;
    goto done;
L4:
    acc += 5;
    goto done;
L5:
    acc += 6;
    goto done;
L6:
    acc += 7;
    goto done;
L7:
    acc += 8;
    goto done;
L8:
    acc += 9;
    goto done;
L9:
    acc += 10;
    goto done;
L10:
    acc += 11;
    goto done;
L11:
    acc += 12;
    goto done;
L12:
    acc += 13;
    goto done;
L13:
    acc += 14;
    goto done;
L14:
    acc += 15;
    goto done;
L15:
    acc += 16;
    goto done;
L16:
    acc += 17;
    goto done;
L17:
    acc += 18;
    goto done;
L18:
    acc += 19;
    goto done;
L19:
    acc += 20;
    goto done;
L20:
    acc += 21;
    goto done;
L21:
    acc += 22;
    goto done;
L22:
    acc += 23;
    goto done;
L23:
    acc += 24;
    goto done;
L24:
    acc += 25;
    goto done;
L25:
    acc += 26;
    goto done;
L26:
    acc += 27;
    goto done;
L27:
    acc += 28;
    goto done;
L28:
    acc += 29;
    goto done;
L29:
    acc += 30;
    goto done;
L30:
    acc += 31;
    goto done;
L31:
    acc += 32;
    goto done;
L32:
    acc += 33;
    goto done;
L33:
    acc += 34;
    goto done;
L34:
    acc += 35;
    goto done;
L35:
    acc += 36;
    goto done;
L36:
    acc += 37;
    goto done;
L37:
    acc += 38;
    goto done;
L38:
    acc += 39;
    goto done;
L39:
    acc += 40;
    goto done;
done:
    return acc;
}

int main(void) {
    long a = 0, b = 0;
    for (int i = 0; i < 80; i++) a += many_gotos(i);
    for (int i = 0; i < 40; i++) b += many_labels(i);
    printf("%ld %ld %d %d\n", a, b, many_gotos(79), many_labels(39));
    return 0;
}
