#include "m2c_prelude.h"

M2C_UNK memset_001258f8();

void FUN_001abd80(void *arg0) {
    s32 var_v0;
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg0, void **, 0x1E4);
    if (temp_v0 != NULL) {
        var_v0 = M2C_FIELD(temp_v0, s32 *, 8);
    } else {
        var_v0 = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x1E8) = var_v0;
    M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x3FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x400) = 0;
    M2C_FIELD(arg0, s32 *, 0x3F8) = 1;
    M2C_FIELD(arg0, s32 *, 0x40C) = 0;
    memset_001258f8((u8 *)arg0 + 0x1F8, 0, 0x200);
    M2C_FIELD(arg0, s32 *, 0x420) = 0x447A0000;
    M2C_FIELD(arg0, s32 *, 0x424) = 0x447A0000;
    M2C_FIELD(arg0, s32 *, 0x428) = 0x447A0000;
    M2C_FIELD(arg0, s32 *, 0x410) = 0;
    M2C_FIELD(arg0, s32 *, 0x414) = 0;
    M2C_FIELD(arg0, s32 *, 0x418) = 0;
    M2C_FIELD(arg0, s32 *, 0x41C) = 0;
}
