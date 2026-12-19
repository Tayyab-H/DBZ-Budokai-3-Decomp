#include "m2c_prelude.h"
typedef struct Obj_001CBA50_a1 Obj_001CBA50_a1;
typedef struct Obj_001CBA50_a1_2C Obj_001CBA50_a1_2C;

/* 0x30 bytes; used by 4 functions; e.g. arg:001CBA50:arg1, arg:001CBA90:arg1, arg:001CC070:arg1 */
struct Obj_001CBA50_a1 {
    u8 pad_0[0x2c];
    Obj_001CBA50_a1_2C * unk_2C; /* 0x2c */
};
typedef char dbz_size_check_Obj_001CBA50_a1[1 - 2 * (sizeof(Obj_001CBA50_a1) != 0x30)];

/* 0xc bytes; used by 4 functions; e.g. arg:001CBA50:arg1>0x2c, arg:001CBA90:arg1>0x2c, arg:001CC070:arg1>0x2c */
struct Obj_001CBA50_a1_2C {
    f32 unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
};
typedef char dbz_size_check_Obj_001CBA50_a1_2C[1 - 2 * (sizeof(Obj_001CBA50_a1_2C) != 0xc)];


void set_character_audio_resource_gain(s32 arg0, f32 arg1);
extern s32 D_00470570;

s32 FUN_001cc0c0(s32 arg0, Obj_001CBA50_a1 *arg1) {
    Obj_001CBA50_a1_2C *temp_a0;

    temp_a0 = arg1->unk_2C;
    set_character_audio_resource_gain(D_00470570 + (temp_a0->unk_4 << 5) + 0x5C4, temp_a0->unk_0);
    return 1;
}
