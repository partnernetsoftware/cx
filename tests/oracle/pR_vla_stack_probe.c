static int exercise_vla(int n) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        volatile unsigned char bytes[n];
        bytes[0] = 11 + i;
        if (n > 1) bytes[n - 1] = 23 + i;
        sum += bytes[0];
        if (n > 1) sum += bytes[n - 1];
    }
    return sum;
}

int main(void) {
    if (exercise_vla(1) != 36) return 1;
    if (exercise_vla(4096) != 108) return 2;
    if (exercise_vla(4097) != 108) return 3;
    if (exercise_vla(8192) != 108) return 4;
    if (exercise_vla(65536) != 108) return 5;
    if (exercise_vla(524288) != 108) return 6;
    return 0;
}
