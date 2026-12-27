/* Every write form through a global pointer to T, for each linkage of the pointer; see gptr_cell.h. */
#define LINK _static
#define GDECL static T *g;
#define LDECL
#define SETG F(set)(base)
#include "gptr_cell.h"
#define LINK _plain
#define GDECL T *g;
#define LDECL
#define SETG F(set)(base)
#include "gptr_cell.h"
#define LINK _extern
#define GDECL extern T *g; T *g;
#define LDECL
#define SETG F(set)(base)
#include "gptr_cell.h"
#define LINK _block
#define GDECL
#define LDECL static T *g;
#define SETG g = F(get)()
#define BLOCK
#include "gptr_cell.h"
static void GP_CAT(gp_run_, N)(void) {
    GP_CAT(GP_CAT(gp_fall, N), _static)(); GP_CAT(GP_CAT(gp_fall, N), _plain)();
    GP_CAT(GP_CAT(gp_fall, N), _extern)(); GP_CAT(GP_CAT(gp_fall, N), _block)();
}
#undef T
#undef N
#undef FLT
