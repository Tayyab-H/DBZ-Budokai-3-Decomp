#include "m2c_prelude.h"
typedef struct Obj_0025F9C0_a1 Obj_0025F9C0_a1;
typedef struct Obj_0025F9C0_a1_2C Obj_0025F9C0_a1_2C;

/* 0x30 bytes; used by 1 functions; e.g. arg:0025F9C0:arg1 */
struct Obj_0025F9C0_a1 {
    u8 pad_0[0x2c];
    Obj_0025F9C0_a1_2C * unk_2C; /* 0x2c */
};
typedef char dbz_size_check_Obj_0025F9C0_a1[1 - 2 * (sizeof(Obj_0025F9C0_a1) != 0x30)];

/* 0x10 bytes; used by 1 functions; e.g. arg:0025F9C0:arg1>0x2c */
struct Obj_0025F9C0_a1_2C {
    f32 unk_0; /* 0x0 */
    f32 unk_4; /* 0x4 */
    f32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
};
typedef char dbz_size_check_Obj_0025F9C0_a1_2C[1 - 2 * (sizeof(Obj_0025F9C0_a1_2C) != 0x10)];


void FUN_0020f470(s32 arg0, f32 arg1, f32 arg2, f32 arg3);

s32 FUN_0025f9c0(s32 arg0, Obj_0025F9C0_a1 *arg1) {
    Obj_0025F9C0_a1_2C *temp_v0;

    temp_v0 = arg1->unk_2C;
    FUN_0020f470(temp_v0->unk_C, temp_v0->unk_8, temp_v0->unk_4, temp_v0->unk_0);
    return 1;
}

