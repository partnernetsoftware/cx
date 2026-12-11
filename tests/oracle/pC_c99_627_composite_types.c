// covers: C99-6.2.7
#include <stdio.h>

typedef int Value;
typedef Value Row[3];
typedef Value (*Callback)(const Value *row);
typedef int (*OtherCallback)(const int *row);

extern Value data[];
extern Row data;
int data[3] = {3, 5, 11};

static Value total(const Value row[3]);
static int total(const int *row);
static int total(const int row[]) { return row[0] + 2 * row[1] + 3 * row[2]; }
static Value apply(Callback cb, const Value *row);
static int apply(OtherCallback cb, const int row[3]) { return cb(row); }

int main(void) {
    Callback f = total;
    OtherCallback g = f;
    Row local = {7, 13, 17};
    printf("%d %d %d %d\n", (int)(sizeof data / sizeof data[0]),
           total(data), apply(g, data), apply(f, local));
    return 0;
}
