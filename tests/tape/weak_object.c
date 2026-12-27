/* Undefined weak objects have no storage. A later definition wins. */
extern int missing __attribute__((weak));
extern __attribute__((weak)) long prefix;
extern char data[17] __attribute__((weak));
extern struct Item { int value; } item __attribute__((weak));
extern int present __attribute__((weak));
static int *absent_addr = &missing;
static int *present_addr = &present;
static int before(void) {
    extern int local __attribute__((weak));
    if (&local || &missing || &prefix || &data || &item) return 1;
    if (absent_addr || !present_addr || present_addr != &present) return 2;
    return present != 42;
}
int present = 42;
int main(void) { return before(); }
