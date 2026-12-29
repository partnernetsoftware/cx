long getdirentries64(int, void *, unsigned long, long *);
struct entry { long getdirentries64; };

int main(void) {
    struct entry e = {0};
    return e.getdirentries64 != 0;
}
