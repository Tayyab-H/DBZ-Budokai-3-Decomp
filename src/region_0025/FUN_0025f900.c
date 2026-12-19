#include "m2c_prelude.h"
typedef struct Obj_0025F900_a1 Obj_0025F900_a1;
typedef struct Obj_0025F900_a1_2C Obj_0025F900_a1_2C;

/* 0x30 bytes; used by 1 functions; e.g. arg:0025F900:arg1 */
struct Obj_0025F900_a1 {
    u8 pad_0[0x2c];
    Obj_0025F900_a1_2C * unk_2C; /* 0x2c */
};
typedef char dbz_size_check_Obj_0025F900_a1[1 - 2 * (sizeof(Obj_0025F900_a1) != 0x30)];

/* 0x8 bytes; used by 1 functions; e.g. arg:0025F900:arg1>0x2c */
struct Obj_0025F900_a1_2C {
    f32 unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
};
typedef char dbz_size_check_Obj_0025F900_a1_2C[1 - 2 * (sizeof(Obj_0025F900_a1_2C) != 0x8)];


void FUN_0020f3b0(f32 arg0, s32 arg1);

s32 FUN_0025f900(s32 arg0, Obj_0025F900_a1 *arg1)
{
  Obj_0025F900_a1_2C *temp_v0;
  temp_v0 = arg1->unk_2C;
  FUN_0020f3b0(temp_v0->unk_0, temp_v0->unk_4 & 0xFFFFFFFF);
  return 1;
}

