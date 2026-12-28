/* Parentheses in declarators, and functions as parameters that have a pointer as their result (C99 6.7.5, 6.7.5.3p11). */
#include <stdio.h>

typedef int (*call)(int);
extern int (one), (many[3]), *(pointers[2]), (((deep))[2]);
int (one) = 1, (many[3]) = {1, 2, 3}, *(pointers[2]) = {&many[1], &many[2]}, (((deep))[2]) = {4, 5};
int *(*(steps[2])) = {pointers, pointers + 1}, (((*far))) = &deep[1];
__signed__ char low = -1;

static int next(int a) { return a + 1; }
int (*(calls[2]))(int) = {next, next};
call table[2] = {next, next};
int (*(*rows)[2])(int) = &table;

static const char *name(void) { return "name"; }
static int first(const char *(void));
static int first(const char *(get)(void)) { return *get(); }
static int sum(char *(p), int *((q)[2])) { return *p + *q[0] + *q[1]; }

int main(void) {
    const char *(*get)(void) = name;
    int (one_more) = 6, (((*near))) = &one_more, (row[2]) = {7, 8};
    int (*(*local)[2])(int) = &table;
    char c = 9;
    printf("%d %d %d %d %d %d\n", one, many[2], *pointers[0], deep[1], **steps[1], *far);
    printf("%d %d %d %d %d\n", calls[1](10), (*rows)[1](20), (*local)[0](30), first(name), sum(&c, pointers));
    printf("%d %d %d %d\n", *near, row[1], (int)sizeof(many), low);
    printf("%d %d\n", _Generic(&table, int (*(*)[2])(int): 1, default: 0),
           _Generic(first, int (*)(const char *(void)): 1, default: 0) + (get == name));
    return 0;
}
