// covers: C99-6.7.5.2
/* C99 6.7.5.2p1: the extent of an array is greater than zero, also where only a pointer to the array is declared. */
int main(void) {
    char (*row)[(int)1 - 2] = 0;
    return row != 0;
}
