#include "m2c_prelude.h"
typedef struct Obj_002ABA10_a1 Obj_002ABA10_a1;
typedef struct Obj_002ABA10_a1_2C Obj_002ABA10_a1_2C;

/* 0x30 bytes; used by 16 functions; e.g. arg:002ABA10:arg1, arg:002ABA40:arg1, arg:002ABAF0:arg1 */
struct Obj_002ABA10_a1 {
    s32 unk_0; /* 0x0 */
    u8 pad_4[0x1c];
    s32 unk_20; /* 0x20 */
    u8 pad_24[0x8];
    Obj_002ABA10_a1_2C * unk_2C; /* 0x2c */
};
typedef char dbz_size_check_Obj_002ABA10_a1[1 - 2 * (sizeof(Obj_002ABA10_a1) != 0x30)];

/* 0x1c bytes; used by 16 functions; e.g. arg:002ABA10:arg1>0x2c, arg:002ABA40:arg1>0x2c, arg:002ABAF0:arg1>0x2c */
struct Obj_002ABA10_a1_2C {
    s32 unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
    s32 unk_18; /* 0x18 */
};
typedef char dbz_size_check_Obj_002ABA10_a1_2C[1 - 2 * (sizeof(Obj_002ABA10_a1_2C) != 0x1c)];


M2C_UNK set_audio_route_state();
s32 start_audio_file_name_on_route();

s32 FUN_002abbb0(s32 arg0, Obj_002ABA10_a1 *arg1) {
    Obj_002ABA10_a1_2C *temp_a0;

    temp_a0 = arg1->unk_2C;
    arg1->unk_0 = start_audio_file_name_on_route(temp_a0->unk_4, arg1->unk_20 + temp_a0->unk_0, 0);
    set_audio_route_state(arg1->unk_0, 1);
    return 1;
}
