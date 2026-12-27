// covers: C99-6.5.5
/* Negative C99-6.5.5 fixture: an operand of * has arithmetic type; a pointer MUST be refused. */
int main(void) {
    char *names[2][3] = { { 0 } };
    char *(*row)[3] = names;
    (*row)[0] = (*row)[1] * 2;
    return 0;
}
