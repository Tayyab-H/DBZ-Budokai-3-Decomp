#include "m2c_prelude.h"

M2C_UNK register_format_dispatch_handler();
extern M2C_UNK D_001AC330[];
extern M2C_UNK D_001AC400[];
extern M2C_UNK D_00468420[];
extern M2C_UNK D_00468428[];

void FUN_001b05a0(void) {
    register_format_dispatch_handler(&(*D_00468420), &(*D_001AC400));
    register_format_dispatch_handler(&(*D_00468428), &(*D_001AC330));
}
