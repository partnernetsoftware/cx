// covers: C99-6.7.3
/* Negative C99-6.7.3 fixture: assignment to const-qualified object MUST be refused. */
int main(void) {
    const int x = 1;
    x = 2;
    return x;
}
