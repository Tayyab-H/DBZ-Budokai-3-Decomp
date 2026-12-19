#include "m2c_prelude.h"
typedef struct Obj_001BCE50_a0 Obj_001BCE50_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001BCE50:arg0 */
struct Obj_001BCE50_a0 {
    u8 pad_0[0xb70];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x130];
    s32 unk_CA4; /* 0xca4 */
    s32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    u8 pad_CB4[0x4];
    s32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0xb60];
    s16 unk_181C; /* 0x181c */
    u8 pad_181E[0x7db];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x3];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    u8 pad_2004[0xc];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Obj_001BCE50_a0[1 - 2 * (sizeof(Obj_001BCE50_a0) != 0x2014)];


M2C_UNK reset_character_animation_action_state();

void FUN_001bce50(Obj_001BCE50_a0 *arg0) {
    arg0->unk_CAE = arg0->unk_CAC;
    arg0->unk_CAC = 0xA;
    if (arg0->unk_CAE == arg0->unk_CAC) {
        arg0->unk_CB0 += 1;
    } else {
        arg0->unk_CB0 = 0;
    }
    arg0->unk_CB2 = 0x40;
    if (arg0->unk_2010 != 0) {
        arg0->unk_CB2 |= 0x8000;
    }
    if (arg0->unk_2011 != 0) {
        arg0->unk_CB2 |= 0x4000;
    }
    arg0->unk_B70 = 0xB;
    if (arg0->unk_1FF9 != 0) {
        arg0->unk_B70 += 0x100;
    }
    reset_character_animation_action_state(arg0);
    arg0->unk_CA4 = 0;
    arg0->unk_CA8 = 0x3DCCCCCD;
    arg0->unk_CB8 = 0;
    arg0->unk_2003 = 1;
    arg0->unk_1FFD = 0;
    arg0->unk_181C = 0;
}
