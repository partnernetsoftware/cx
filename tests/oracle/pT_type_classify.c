#include <stdio.h>

enum unsigned_short_double { mode_three = 3 };
typedef unsigned short Uint;
typedef Uint long_name;

static long first(long *char_data, int pick) {
    return (pick ? char_data : char_data)[1];
}

int main(void) {
    unsigned int high = 65539u;
    long direct = (long)(enum unsigned_short_double)high;
    enum unsigned_short_double mode = (enum unsigned_short_double)high;
    long loaded = mode;
    long_name narrow = (long_name)high;
    long values[2] = {257L, 65539L};
    printf("%u %ld %ld %ld\n", (unsigned)narrow, direct, loaded, first(values, 1));
    return 0;
}
