#include <stdio.h>

static int first(int key) {
    int result = 0;
    switch (key++) {
    default: result = 10;
    case 2: result += 2; break;
    case 3: result = 300;
    }
    return result + key;
}

static int middle(int key) {
    int result = 0;
    switch (key) {
    case 1: result = 100;
    default: result += 10;
    case 2: result += 2; break;
    case 3: result = 300; break;
    }
    return result;
}

static int last(int key) {
    switch (key) {
    case 1: return 100;
    default: return 200;
    }
}

static int only(int key) {
    int result = 1;
    switch (key) {
    default: result += 3;
    }
    switch (key) {
    case 7: result += 20;
    }
    return result;
}

int main(void) {
    printf("%d %d %d\n", first(2), first(3), first(4));
    printf("%d %d %d %d\n", middle(1), middle(2), middle(3), middle(4));
    printf("%d %d\n", last(1), last(2));
    printf("%d %d\n", only(6), only(7));
    return 0;
}
