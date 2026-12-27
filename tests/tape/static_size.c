/* Keep this sparse: touch only the boundaries of each static object. */
static unsigned char data[200 << 20];
static unsigned char table[20 << 20] = {17, 29};
static unsigned long tail;

int main(void) {
    static unsigned char local[3 << 20];
    unsigned long last = sizeof data - 1;
    if (data[0] || data[64 << 20] || data[last] || tail || local[sizeof local - 1]) return 1;
    if (table[0] != 17 || table[1] != 29 || table[sizeof table - 1]) return 2;
    data[0] = 3;
    data[64 << 20] = 5;
    data[last] = 7;
    table[sizeof table - 1] = 11;
    tail = 13;
    local[sizeof local - 1] = 19;
    return data[0] != 3 || data[64 << 20] != 5 || data[last] != 7 ||
           table[sizeof table - 1] != 11 || tail != 13 || local[sizeof local - 1] != 19;
}
