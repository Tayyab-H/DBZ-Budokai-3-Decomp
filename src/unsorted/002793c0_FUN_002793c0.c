#include "m2c_prelude.h"

M2C_UNK FUN_00277310();
s32 FUN_00283bf0();
M2C_UNK FUN_00283c20();
extern void D_002794D0(void);
extern void *D_0047080C;

void FUN_002793c0(void *arg0) {
    void (*var_v0)(void);

    M2C_FIELD(D_0047080C, s32 *, 0xA0) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0xA0) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0x100) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0x100) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0x130) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0x130) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0x190) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0x190) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0xD0) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0xD0) + 1);
    FUN_00277310();
    if (FUN_00283bf0() == 8) {
        var_v0 = D_002794D0;
        *((void (**)(void))((u8 *)arg0 + 0x1c)) = var_v0 == 0 ? 0 : var_v0;
        FUN_00283c20();
    }
}
