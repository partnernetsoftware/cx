/* Names of more than 80 characters that differ in the last one only: functions with and without external linkage,
 * objects at file and block scope, and pointers to the functions. */
#include <stdio.h>

int a_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1(int x) { return x + 1; }
int a_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2(int x) { return x + 2; }
static int sa_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1(int x) { return x * 3; }
static int sa_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2(int x) { return x * 5; }
int ga_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1 = 11, ga_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2 = 22;
static int za_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1, za_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2[3];
static int (*ta_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1)(int) = a_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1;
static int (*ta_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2)(int) = sa_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2;
int (*ua_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1)(int) = sa_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1;
int (*ua_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2)(int) = a_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2;

int main(void) {
    static int la_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1 = 7, la_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2 = 8;
    int (*p)(int) = a_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2;
    int (*q)(int) = sa_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1;
    za_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1 = 5;
    za_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2[2] = 6;
    printf("%d %d %d %d\n", a_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1(1), a_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2(1),
           sa_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1(1), sa_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2(1));
    printf("%d %d\n", p(10), q(10));
    printf("%d %d\n", ta_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1(10), ta_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2(10));
    printf("%d %d\n", ua_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1(10), ua_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2(10));
    printf("%d %d\n", ga_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1, ga_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2);
    printf("%d %d %d\n", za_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1, za_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2[1], za_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2[2]);
    la_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1++;
    printf("%d %d\n", la_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_1, la_function_with_a_name_that_is_much_longer_than_the_sixty_three_characters_of_a_label_slot_2);
    return 0;
}
