#include "m2c_prelude.h"
typedef struct CharacterAnimationCommand CharacterAnimationCommand;

/* 0x2014 bytes; used by 2 functions; e.g. arg:001BCA80:arg0, arg:001E3240:arg0 */
struct CharacterAnimationCommand {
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
    u8 pad_181E[0x276];
    s32 unk_1A94; /* 0x1a94 */
    u8 pad_1A98[0x561];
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
typedef char dbz_size_check_CharacterAnimationCommand[1 - 2 * (sizeof(CharacterAnimationCommand) != 0x2014)];


/* Warning: missing "jr $ra" in last block of FUN_001bca80 (.L001BCBC8). */

M2C_UNK begin_character_animation_command_52_if_idle();
M2C_UNK reset_character_animation_action_state();
M2C_UNK set_character_status_property_value_if_valid();

void FUN_001bca80(CharacterAnimationCommand *arg0) {
    s16 temp_v0;

    arg0->unk_CAE = arg0->unk_CAC;
    arg0->unk_CAC = 0xB;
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
    arg0->unk_B70 = 0xC;
    if (arg0->unk_1FF9 != 0) {
        arg0->unk_B70 += 0x100;
    }
    reset_character_animation_action_state(arg0);
    arg0->unk_CA4 = 0x3F333333;
    arg0->unk_CA8 = 0x3E99999A;
    arg0->unk_CB8 = 0;
    arg0->unk_2003 = 1;
    arg0->unk_1FFD = 0;
    arg0->unk_181C = 0;
    begin_character_animation_command_52_if_idle(arg0);
    set_character_status_property_value_if_valid(arg0, 0x20, 0);
}
