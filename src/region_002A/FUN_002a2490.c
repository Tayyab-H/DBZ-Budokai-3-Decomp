#include "m2c_prelude.h"

extern M2C_UNK D_002A2480[];

s32 FUN_002a2490(u8 *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &(*D_002A2480);
    return 3;
}
