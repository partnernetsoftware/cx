// covers: C99-6.2.1
/* Two enumeration tags with 62 common characters in two scopes: only the inner type has a sign. */
#include <stdio.h>
enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_a { A0, A1 };
int main(void) {
    enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_b { B0 = -1, B1 };
    enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_a v = A0;
    v = v - 1;
    printf("%d %d %d\n", v < 0, (enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_a)-1 < 0, (enum tag_whose_first_sixty_two_characters_are_the_same_in_all_four_b)-1 < 0);
    return 0;
}
