#include "m2c_prelude.h"

extern u8 D_00450B60[];

void *FUN_00240f10(s32 arg0, s32 arg1) {
    return (u8 *)&D_00450B60 + (arg0 * 0x28) + (arg1 * 5);
}
