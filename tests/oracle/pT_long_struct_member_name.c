/* Regression test: struct/union member names of 32..63 chars (including shared 31-char prefix) on all 6 targets. */
#include <stdio.h>

struct LongNames {
    int shared_prefix_for_thirty_one_ch_alpha;
    int shared_prefix_for_thirty_one_ch_beta;
    long len_63_abcdefghijklmnopqrstuvwxyz_0123456789_ABCDEFGHIJKLMNOPQ;
};

union LongUnion {
    int member_name_with_thirty_two_char;
    long member_name_with_thirty_two_ch_2;
};

int main(void) {
    struct LongNames s = {
        .shared_prefix_for_thirty_one_ch_alpha = 11,
        .shared_prefix_for_thirty_one_ch_beta = 22,
        .len_63_abcdefghijklmnopqrstuvwxyz_0123456789_ABCDEFGHIJKLMNOPQ = 333
    };
    struct LongNames *p = &s;
    p->shared_prefix_for_thirty_one_ch_alpha += 1;
    p->shared_prefix_for_thirty_one_ch_beta += 2;
    union LongUnion u;
    u.member_name_with_thirty_two_ch_2 = 0;
    u.member_name_with_thirty_two_char = 44;
    printf("%d %d %ld %d\n",
           s.shared_prefix_for_thirty_one_ch_alpha,
           p->shared_prefix_for_thirty_one_ch_beta,
           p->len_63_abcdefghijklmnopqrstuvwxyz_0123456789_ABCDEFGHIJKLMNOPQ,
           u.member_name_with_thirty_two_char);
    return 0;
}
