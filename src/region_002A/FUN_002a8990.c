#include "m2c_prelude.h"

M2C_UNK register_format_dispatch_handler();
extern M2C_UNK D_002A8970[];
extern M2C_UNK D_002A8980[];
extern M2C_UNK D_0046EAF8[];
extern M2C_UNK D_0046EB00[];

void FUN_002a8990(void) {
    register_format_dispatch_handler(&(*D_0046EAF8), &(*D_002A8980));
    register_format_dispatch_handler(&(*D_0046EB00), &(*D_002A8970));
}
