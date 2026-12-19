#include "m2c_prelude.h"

M2C_UNK FUN_001a8770();
M2C_UNK reset_character_animation_action_state();

void FUN_001b8600(void *arg0) {
    u8 *s0;
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0xCAE) = (s16) M2C_FIELD(arg0, s16 *, 0xCAC);
    M2C_FIELD(arg0, s16 *, 0xCAC) = 0x17;
    s0 = arg0;
    if (M2C_FIELD(arg0, s16 *, 0xCAE) == M2C_FIELD(arg0, s16 *, 0xCAC)) {
        M2C_FIELD(s0, s16 *, 0xCB0) = M2C_FIELD(s0, s16 *, 0xCB0) + 1;
    } else {
        M2C_FIELD(s0, s16 *, 0xCB0) = 0;
    }
    temp_v0 = M2C_FIELD(s0, s16 *, 0xCAC);
    switch (temp_v0) {
    case 0:
        M2C_FIELD(s0, u16 *, 0xCB2) = 1U;
        break;
    case 1:
        M2C_FIELD(s0, u16 *, 0xCB2) = 2U;
        break;
    case 4:
        M2C_FIELD(s0, u16 *, 0xCB2) = 4U;
        break;
    case 5:
        M2C_FIELD(s0, u16 *, 0xCB2) = 8U;
        break;
    case 6:
        M2C_FIELD(s0, u16 *, 0xCB2) = 0x10U;
        break;
    case 7:
    case 8:
        M2C_FIELD(s0, u16 *, 0xCB2) = 0x20U;
        break;
    case 9:
        M2C_FIELD(s0, u16 *, 0xCB2) = 0x40U;
        break;
    case 11:
        M2C_FIELD(s0, u16 *, 0xCB2) = 0x80U;
        break;
    default:
        M2C_FIELD(s0, u16 *, 0xCB2) = 0U;
        break;
    }
    if (M2C_FIELD(s0, s8 *, 0x2010) != 0) {
        M2C_FIELD(s0, u16 *, 0xCB2) = (u16) (M2C_FIELD(s0, u16 *, 0xCB2) | 0x8000);
    }
    if (M2C_FIELD(s0, s8 *, 0x2011) != 0) {
        M2C_FIELD(s0, u16 *, 0xCB2) = (u16) (M2C_FIELD(s0, u16 *, 0xCB2) | 0x4000);
    }
    M2C_FIELD(s0, s8 *, 0x1FF9) = 0;
    M2C_FIELD(s0, s32 *, 0xB70) = (s32) (M2C_FIELD(s0, s8 *, 0x183C) + 0xA6);
    reset_character_animation_action_state(s0);
    M2C_FIELD(s0, s32 *, 0xCA4) = 0x3F800000;
    M2C_FIELD(s0, s32 *, 0xCA8) = 0;
    M2C_FIELD(s0, s32 *, 0xCB8) = 0;
    M2C_FIELD(s0, s8 *, 0x2003) = 0;
    M2C_FIELD(s0, s8 *, 0x1FFD) = 0;
    M2C_FIELD(s0, s16 *, 0x181C) = 0;
    FUN_001a8770(2, 0);
}
