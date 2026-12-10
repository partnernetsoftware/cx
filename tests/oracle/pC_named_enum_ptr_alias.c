#include <stdio.h>

enum Value { LOW = -5, MID = 100, HIGH };
static enum Value values[] = {LOW, MID, HIGH};
static enum Value current = HIGH;
enum Inline { NEXT = 22 } inline_value = NEXT;

typedef short *SmallPtr;
typedef SmallPtr *SmallPtrPtr;
typedef SmallPtrPtr SameDepth;
struct Holder { SameDepth field; int marker; };
static SameDepth saved;

static short load(SmallPtrPtr value) { return **value; }

int main(void) {
    short value = -88;
    SmallPtr p = &value;
    SmallPtrPtr q = &p, alias = &p;
    SameDepth *extra = &q;
    struct Holder holder;
    holder.field = alias;
    holder.marker = 9;
    saved = holder.field;
    **saved = -123;
    current = values[0];
    printf("%d %d %d %d %d %d %d\n", (int)current, (int)values[2], (int)inline_value,
           (int)load((SmallPtrPtr)saved), (int)***extra, (int)**holder.field, holder.marker);
    return 0;
}
