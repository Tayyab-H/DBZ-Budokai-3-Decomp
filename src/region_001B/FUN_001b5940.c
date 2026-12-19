#include "m2c_prelude.h"
#include "character_animation_action_abi.h"
typedef struct Obj_001B5940_a0 Obj_001B5940_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001B5940:arg0 */
struct Obj_001B5940_a0 {
    u8 pad_0[0xb70];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x130];
    s32 unk_CA4; /* 0xca4 */
    s32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    u8 pad_CB6[0x2];
    s32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0xb60];
    s16 unk_181C; /* 0x181c */
    u8 pad_181E[0x7db];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x3];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0xb];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Obj_001B5940_a0[1 - 2 * (sizeof(Obj_001B5940_a0) != 0x2014)];


/* Warning: missing "jr $ra" in last block of FUN_001b5940 (.L001B5A98). */

M2C_UNK reset_character_animation_action_state();
M2C_UNK add_character_status_property_value();

void FUN_001b5940(u8 *actor) {
  Obj_001B5940_a0 *arg0 = (Obj_001B5940_a0 *)(void *)actor;

    arg0->unk_CAE = arg0->unk_CAC;
    arg0->unk_CAC = 0x23;
    if (arg0->unk_CAE == arg0->unk_CAC) {
        arg0->unk_CB0 += 1;
    } else {
        arg0->unk_CB0 = 0;
    }
    switch (arg0->unk_CAC) {
    case 0:
        arg0->unk_CB2 = 1;
        break;
    case 1:
        arg0->unk_CB2 = 2;
        break;
    case 4:
        arg0->unk_CB2 = 4;
        break;
    case 5:
        arg0->unk_CB2 = 8;
        break;
    case 6:
        arg0->unk_CB2 = 0x10;
        break;
    case 7:
    case 8:
        arg0->unk_CB2 = 0x20;
        break;
    case 9:
        arg0->unk_CB2 = 0x40;
        break;
    case 11:
        arg0->unk_CB2 = 0x80;
        break;
    default:
        arg0->unk_CB2 = 0;
        break;
    }
    if (arg0->unk_2010 != 0) {
        arg0->unk_CB2 |= 0x8000;
    }
    if (arg0->unk_2011 != 0) {
        arg0->unk_CB2 |= 0x4000;
    }
    arg0->unk_B70 = (arg0->unk_CB4 != 0) ? 0x26 : 0x2C;
    if (arg0->unk_1FF9 != 0) {
        arg0->unk_B70 += 0x100;
    }
    reset_character_animation_action_state(arg0);
    arg0->unk_CA4 = 0x3F800000;
    arg0->unk_CA8 = 0;
    arg0->unk_CB8 = 0;
    arg0->unk_2003 = 0;
    arg0->unk_1FFD = 1;
    arg0->unk_181C = 0;
    arg0->unk_2004 = 0;
    FUN_001dd680(arg0, 0);
    add_character_status_property_value(arg0, 0x12, 1);
}
