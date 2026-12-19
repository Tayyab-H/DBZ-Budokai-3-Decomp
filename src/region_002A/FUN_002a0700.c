#include "m2c_prelude.h"

extern void *D_004708CC;

void FUN_002a0700(s32 arg0, s32 arg1, void *arg2) {
    void *temp_v1;

    s32 *tbl = (s32 *)M2C_FIELD(D_004708CC, s32 *, 0x4C);

    temp_v1 = (void *)(tbl[arg0] + (arg1 * 0x2C));
    M2C_FIELD(temp_v1, f32 *, 8) = (f32) M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(temp_v1, f32 *, 0x10) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(temp_v1, f32 *, 0xC) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(temp_v1, s32 *, 0x14) = 0;
    M2C_FIELD(temp_v1, s32 *, 0x18) = 0;
}
