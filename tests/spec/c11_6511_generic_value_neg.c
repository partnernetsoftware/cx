/* An association is one assignment expression: nothing may follow it before the comma. */
int main(void) { return _Generic(1, int: 2 3, default: 1); }
