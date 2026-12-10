int printf(const char *, ...);
typedef int Open[];
typedef int Unit[1];
typedef Unit Grid[2][3];
int source[];
extern const Grid external_grid;
typedef int Counter(void);
extern Counter bump;
int count;
int bump(void) { return ++count; }

int main(void) {
    Open one = { 7 }, three = { 8, (1, 9), 10 };
    typeof(source) from = { 11, 12 };
    Grid grid = { { { 13 }, { 14 } }, { { 15 } } };
    int *ptr = (Open){ 24, 25 };
    int bytes = sizeof((Open){ bump(), 99, });
    printf("%d %d %d %d %d %d %d %d %d %d\n",
        (int)sizeof one, (int)sizeof three, three[1], from[1],
        (int)sizeof(Grid), grid[1][0][0], grid[1][2][0], ptr[1], bytes, count);
    return 0;
}

int source[4];
