/* Identifiers that differ only after their 63rd character are different names: objects, functions, tags,
   members, typedef names, enumeration constants, labels, parameters and locals.  __func__ keeps the name. */
#include <stdio.h>

int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_1 = 1;
long long shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_2 = 2;
static short shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_3 = 3;
int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa = 4;
int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_[2] = { 5, 6 };

struct shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_S { char a; };
struct shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_T { int a[4]; };
union shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_U { short a; };
struct Members {
    int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_m;
    char shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_n;
    unsigned shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_o : 5;
};
typedef char shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_c;
typedef int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_i;
enum { shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_E = 7,
       shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_F };

static int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_f(int a) {
    printf("%s %d\n", __func__, (int)sizeof __func__);
    return a + 1;
}
int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_g(int a) {
    static int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_s = 20;
    printf("%s\n", __func__);
    return a + ++shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_s;
}

static int jump(int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_x,
                int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_y) {
    int shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_z = 100;
    if (shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_x)
        goto shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_L;
    if (shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_y)
        goto shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_M;
    return shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_z;
shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_L:
    return shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_z + 1;
shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_M:
    return shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_z + 2;
}

#define shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_D 9
#define TEXT(x) #x

int main(void) {
    struct Members m = { 1000, 11, 12 };
    int (*call)(int) = shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_f;
    int more_than_one_hundred_and_twenty_seven_characters_long_name_which_no_table_of_the_compiler_holds_in_full_aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa_1 = 1;
    int more_than_one_hundred_and_twenty_seven_characters_long_name_which_no_table_of_the_compiler_holds_in_full_aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa_2 = 2;
    printf("%d %lld %d %d %d\n", shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_1,
           shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_2,
           shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_3,
           shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa,
           shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_[1]);
    printf("%d %d %d\n", (int)sizeof(struct shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_S),
           (int)sizeof(struct shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_T),
           (int)sizeof(union shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_U));
    printf("%d %d %d\n", m.shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_m,
           m.shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_n,
           (int)(&m)->shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_o);
    printf("%d %d %d %d\n", (int)sizeof(shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_c),
           (int)sizeof(shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_i),
           shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_E,
           shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_F);
    printf("%d\n", call(1));
    printf("%d\n", shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_g(1));
    printf("%d %d %d\n", jump(0, 0), jump(1, 0), jump(0, 1));
    printf("%d %s\n", shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_D,
           TEXT(shared_prefix_of_sixty_three_characters_for_identifiers_aaaaaaa_D));
    printf("%d\n", more_than_one_hundred_and_twenty_seven_characters_long_name_which_no_table_of_the_compiler_holds_in_full_aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa_1 * 10 +
           more_than_one_hundred_and_twenty_seven_characters_long_name_which_no_table_of_the_compiler_holds_in_full_aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa_2);
    return 0;
}
