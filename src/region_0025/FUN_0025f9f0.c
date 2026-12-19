#include "m2c_prelude.h"
typedef struct Obj_0025ED90_a1 Obj_0025ED90_a1;
typedef struct Obj_0025ED90_a1_2C Obj_0025ED90_a1_2C;

/* 0x30 bytes; used by 25 functions; e.g. arg:0025ED90:arg1, arg:0025EEE0:arg1, arg:0025F0C0:arg1 */
struct Obj_0025ED90_a1 {
    u8 pad_0[0x2c];
    Obj_0025ED90_a1_2C * unk_2C; /* 0x2c */
};
typedef char dbz_size_check_Obj_0025ED90_a1[1 - 2 * (sizeof(Obj_0025ED90_a1) != 0x30)];

/* 0x18 bytes; used by 25 functions; e.g. arg:0025ED90:arg1>0x2c, arg:0025EEE0:arg1>0x2c, arg:0025F0C0:arg1>0x2c */
struct Obj_0025ED90_a1_2C {
    f32 unk_0; /* 0x0 */
    f32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
};
typedef char dbz_size_check_Obj_0025ED90_a1_2C[1 - 2 * (sizeof(Obj_0025ED90_a1_2C) != 0x18)];


void FUN_0020f4a0(s32 arg0, f32 arg1, f32 arg2);

s32 FUN_0025f9f0(s32 arg0, Obj_0025ED90_a1 *arg1) {
    Obj_0025ED90_a1_2C *temp_v0;

    temp_v0 = arg1->unk_2C;
    FUN_0020f4a0(temp_v0->unk_8, temp_v0->unk_4, temp_v0->unk_0);
    return 1;
}
