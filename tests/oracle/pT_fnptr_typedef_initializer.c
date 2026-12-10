#include <stddef.h>
#include <stdio.h>

typedef void (*wire_fn)(int);
typedef struct { wire_fn on_wire; } Options;

static void callback(int value) {
    printf("cb=%d\n", value);
}

static void send(Options *options) {
    wire_fn fn = options ? options->on_wire : NULL;
    if (fn) fn(42);
    else puts("no callback");
}

int main(void) {
    Options options;
    options.on_wire = callback;
    send(&options);
    send(NULL);
    return 0;
}
