/* Every character of a macro name and of a parameter name is significant, also past the 63 of C99 5.2.4.1:
   object-like and function-like macros, #ifdef, #if, defined, #undef, # and ##, push_macro. */
#include <stdio.h>

#define shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one 1
#define shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_two 2
#define shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_f(x) ((x) + 30)
#define shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_g(x) ((x) + 40)
#define shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_undone 5
#undef shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_undone_not
#undef shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_two_not
#define name_of_exactly_sixty_three_characters_for_the_boundary_case_ab 63
#define name_of_exactly_sixty_three_characters_for_the_boundary_case_abc 64
#define name_of_exactly_sixty_three_characters_for_the_boundary_case_a 62

#define PARAMS(parameter_with_thirty_one_equals_one, parameter_with_thirty_one_equals_two) \
    (parameter_with_thirty_one_equals_one * 10 + parameter_with_thirty_one_equals_two)
#define TEXT(shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_p, \
             shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_q) \
    #shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_q
#define GLUE(parameter_with_thirty_one_equals_one, parameter_with_thirty_one_equals_two) \
    parameter_with_thirty_one_equals_two##parameter_with_thirty_one_equals_one

#ifdef shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_none
static int none = 1;
#else
static int none = 0;
#endif
#if shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one == 1 && \
    shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_two == 2 && \
    !defined shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_three
static int cond = 1;
#else
static int cond = 0;
#endif

#pragma push_macro("shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one")
#undef shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one
#define shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one 11
static int pushed = shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one;
#pragma pop_macro("shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one")

int main(void) {
    int ab = 12;
    printf("%d %d\n", shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_one,
           shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_two);
    printf("%d %d %d\n", shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_f(1),
           shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_g(1),
           shared_prefix_of_sixty_three_characters_for_macro_names_aaaaaaa_undone);
    printf("%d %d %d\n", name_of_exactly_sixty_three_characters_for_the_boundary_case_ab,
           name_of_exactly_sixty_three_characters_for_the_boundary_case_abc,
           name_of_exactly_sixty_three_characters_for_the_boundary_case_a);
    printf("%d %s %d\n", PARAMS(1, 2), TEXT(left, right), GLUE(b, a));
    printf("%d %d %d\n", none, cond, pushed);
    return 0;
}
