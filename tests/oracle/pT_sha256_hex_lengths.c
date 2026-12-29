/* cx_sha256_hex against sha256sum at the lengths where the padding changes. A compiler without the
 * builtin has nothing to compare and prints the same line. */
#include <stdio.h>
#include <string.h>

static unsigned char text[1 << 20];
static const struct { int length; const char *digest; } want[] = {
    {0, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"},
    {1, "49994461d6b46390f014c8c5275a8591ef8764760afe2739cee23f6fbe285778"},
    {55, "48cab344faa43822576f85e6fcd6fb28568b116a195a0c2325d380a274ac550a"},
    {56, "351adbeea5fe581b009b5325e79324c388cce5db1e5c778b14fcc3daa481068a"},
    {63, "da65329f4cc1b9deaba09a8a3c09957b5ab1ff5c692ad557921b362430ef4d4a"},
    {64, "a17eb65f63398a17ca56f962a00ebc8306dc2c7fc0bb07c39840fd71b6f8e72e"},
    {65, "a542d59d459e46ed567503aa8cc301d96ed922af7a49349c01f0f7e22fecd318"},
    {119, "2dd0a848fc8c333d337b200d7e35bd8add0da86cb3792ef7eace11ba55cc0caf"},
    {120, "45d05ea895c7b755c79084dba8f0f5ceb04cc7506c14446e415161808e244cab"},
    {1048576, "3dbac2f942957e365de60b4316ada461206b725f9446456bc85be911fb542ce8"},
};

int main(void) {
    unsigned x = 1;
    int wrong = 0;
    for (int i = 0; i < 1 << 20; i++) { x = x * 1103515245u + 12345u; text[i] = (unsigned char)(x >> 16); }
#if defined(__cx__)
    for (int i = 0; i < (int)(sizeof want / sizeof want[0]); i++) {
        char hex[65];
        cx_sha256_hex(text, want[i].length, hex);
        if (strcmp(hex, want[i].digest)) { printf("length %d: %s\n", want[i].length, hex); wrong++; }
    }
#endif
    printf("wrong %d\n", wrong);
    return 0;
}
