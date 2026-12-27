/* A typedef of an array, of a function or of a pointer to one keeps that type in an extern function result, in an object
 * of the file and in a further typedef. */
int printf(const char *, ...);

typedef int Row[3];
typedef Row *RowPtr;
typedef int Long[40];
typedef Long *LongPtr;
typedef int Fn(int);
typedef Fn *FnPtr;
typedef Fn Same;
typedef FnPtr Again;

Row rows[4] = { { 1, 2, 3 }, { 4, -5, 6 }, { 7, 8, 9 } };
Long longs[3];
RowPtr current = rows;
static RowPtr later;
LongPtr far;
FnPtr table[3];
extern Row grid[];
extern Row line;
RowPtr (*get)(int);
static Same *single;
struct holder { char tag; FnPtr call; Again more[2]; } holder;

extern Row *row_at(int);
extern RowPtr row_ptr(int);
extern FnPtr pick(int);
extern RowPtr shared;
extern FnPtr action;

static int twice(int x) { return 2 * x; }
static int bytes(const void *a, const void *b) { return (int)((const char *)a - (const char *)b); }

int main(void) {
    int one = 1;
    later = rows;
    far = longs;
    single = twice;
    table[1] = twice;
    holder.call = twice;
    holder.more[1] = twice;
    printf("%d %d %d\n", bytes(row_at(0) + 1, rows), (*(row_at(0) + 1))[1], row_at(1)[1][2]);
    printf("%d %d\n", bytes(row_ptr(1) + one, rows), (int)sizeof *row_ptr(0));
    printf("%d %d %d\n", bytes(current + 1, rows), (*(later + 1))[1], (int)sizeof *current);
    current++;
    ++far;
    printf("%d %d %d\n", bytes(current, rows), bytes(far, longs), (*current)[0]);
    printf("%d\n", (int)sizeof table);
    get = row_ptr;
    shared++;
    printf("%d %d %d\n", bytes(shared, rows), (int)sizeof *shared, action(20));
    printf("%d %d %d\n", (int)sizeof *(grid + 1), (int)sizeof line, bytes(get(0) + 1, rows));
    printf("%d %d %d %d\n", single(6), holder.call(7), holder.more[1](8), pick(1)(9));
    printf("%d %d\n", bytes(holder.more, &holder), (int)sizeof holder);
    return 0;
}

Row *row_at(int n) { return rows + n; }
RowPtr row_ptr(int n) { return rows + n; }
FnPtr pick(int n) { return n ? twice : 0; }
Row grid[2];
Row line;
RowPtr shared = rows;
FnPtr action = twice;
