#include "m2c_prelude.h"

M2C_UNK FUN_00277310();
s32 get_scene_runtime_mode();
extern M2C_UNK D_002794D0[];
extern u8 *D_0047080C;

void FUN_00278ca0(u8 *arg0) {
    M2C_UNK *var_v1;

    M2C_FIELD(D_0047080C, s32 *, 0xA0) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0xA0) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0x100) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0x100) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0x130) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0x130) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0x190) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0x190) + 1);
    M2C_FIELD(D_0047080C, s32 *, 0xD0) = (s32) (M2C_FIELD(D_0047080C, s32 *, 0xD0) + 1);
    FUN_00277310();
    if (get_scene_runtime_mode() == 6) {
        var_v1 = &(*D_002794D0);
        if (&(*D_002794D0) == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
