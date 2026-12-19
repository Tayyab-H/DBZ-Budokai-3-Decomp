#include "m2c_prelude.h"

M2C_UNK FUN_002a8a20();
extern M2C_UNK D_004B4B40[];

void FUN_0030f270(u8 *arg0) {
    s16 temp_a2;
    s32 temp_a3;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 *temp_v0;
    u8 *temp_v1;

    temp_a2 = M2C_FIELD(arg0, s16 *, 0xC);
    temp_a3 = M2C_FIELD(arg0, s32 *, 8);
    temp_a1 = (u8 *)temp_a3 + (temp_a2 * 0xC);
    temp_v1 = (u8 *)temp_a3 + (temp_a2 * 0xE);
    M2C_FIELD(temp_a1, s8 *, 0x258) = 0;
    M2C_FIELD(temp_a1, s8 *, 0x259) = 0;
    M2C_FIELD(temp_a1, s8 *, 0x25A) = 0;
    M2C_FIELD(temp_a1, s8 *, 0x25B) = 0;
    M2C_FIELD(temp_a1, s8 *, 0x25C) = 0;
    M2C_FIELD(temp_a1, s8 *, 0x25D) = 0;
    M2C_FIELD(temp_a1, s8 *, 0x25E) = 0;
    M2C_FIELD(temp_a1, s8 *, 0x25F) = 0;
    M2C_FIELD(temp_a1, s32 *, 0x260) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x44) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x46) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x48) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x4A) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x4C) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x4E) = 0;
    M2C_FIELD(temp_v1, s16 *, 0x50) = 0;
    temp_v0 = (u8 *)&(*D_004B4B40) +(M2C_FIELD(arg0, s16 *, 0xC) * 0x1210);
    M2C_FIELD(temp_v0, s8 *, 0x1327) = 0;
    temp_s0 = temp_v0 + 0x140;
    M2C_FIELD(temp_v0, s8 *, 0x1328) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x1329) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x132A) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x132B) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x132C) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x132D) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x132E) = 0;
    FUN_002a8a20(temp_s0 + 0x11F0, temp_a1, temp_a2, temp_a3);
    M2C_FIELD(temp_s0, s32 *, 0x1200) = 0;
}
