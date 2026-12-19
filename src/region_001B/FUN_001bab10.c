#include "m2c_prelude.h"
typedef struct Obj_001BAB10_a0 Obj_001BAB10_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001BAB10:arg0 */
struct Obj_001BAB10_a0 {
    u8 pad_0[0xd4];
    s32 unk_D4; /* 0xd4 */
    u8 pad_D8[0xa98];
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
    u8 pad_181E[0x20];
    s8 unk_183E; /* 0x183e */
    u8 pad_183F[0x7ba];
    s8 unk_1FF9; /* 0x1ff9 */
    s8 unk_1FFA; /* 0x1ffa */
    u8 pad_1FFB[0x2];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0xb];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x1];
    s8 unk_2013; /* 0x2013 */
};
typedef char dbz_size_check_Obj_001BAB10_a0[1 - 2 * (sizeof(Obj_001BAB10_a0) != 0x2014)];


M2C_UNK FUN_001a8770();
M2C_UNK reset_character_animation_action_state();

void FUN_001bab10(Obj_001BAB10_a0 *arg0) {
    s16 temp_a1;
    s16 temp_v0;

    arg0->unk_CAE = arg0->unk_CAC;
    arg0->unk_CAC = 0x11;
    if (arg0->unk_CAE == arg0->unk_CAC) {
        arg0->unk_CB0 += 1;
    } else {
        arg0->unk_CB0 = 0;
    }
    temp_v0 = arg0->unk_CAC;
    switch (temp_v0) {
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
    arg0->unk_1FF9 = 0;
    temp_a1 = arg0->unk_CB4;
    arg0->unk_B70 = (temp_a1 != 0) ? 0x83 : 0x8D;
    reset_character_animation_action_state(arg0, temp_a1);
    arg0->unk_CA4 = 0x3F800000;
    arg0->unk_CA8 = 0;
    arg0->unk_CB8 = 0;
    arg0->unk_2003 = 0;
    arg0->unk_1FFD = 0;
    arg0->unk_181C = 0;
    arg0->unk_1FFA = 1;
    if ((arg0->unk_CAE == 0x14) && (arg0->unk_183E != 0)) {
        arg0->unk_1FFA = -1;
    }
    arg0->unk_D4 = 0;
    if (arg0->unk_2013 == 1) {
        arg0->unk_2004 = 0;
    }
    FUN_001a8770(2, 0);
}
