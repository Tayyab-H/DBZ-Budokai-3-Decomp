#include "m2c_prelude.h"

M2C_UNK clear_async_read_runtime_config();
M2C_UNK memset_001258f8();
extern u8 D_0058C5B0[0x110];
extern u8 D_0058C6C0[0x3D4];

void FUN_00243ed0(void) {
    clear_async_read_runtime_config();
    memset_001258f8(&D_0058C6C0, 0, 0x3D4);
    memset_001258f8(&D_0058C5B0, 0, 0x110);
}
