#include "m2c_prelude.h"
typedef struct Obj_001CB0A0_a1 Obj_001CB0A0_a1;
typedef struct Obj_001CB0A0_a1_2C Obj_001CB0A0_a1_2C;

/* 0x44 bytes; used by 8 functions; e.g. arg:001CB0A0:arg1, arg:001CB120:arg1, arg:001CB180:arg1 */
struct Obj_001CB0A0_a1 {
    u32 unk_0; /* 0x0 */
    u8 pad_4[0x28];
    Obj_001CB0A0_a1_2C * unk_2C; /* 0x2c */
    u8 pad_30[0x10];
    f32 unk_40; /* 0x40 */
};
typedef char dbz_size_check_Obj_001CB0A0_a1[1 - 2 * (sizeof(Obj_001CB0A0_a1) != 0x44)];

/* 0x16c bytes; used by 7 functions; e.g. arg:001CB0A0:arg1>0x2c, arg:001CB120:arg1>0x2c, arg:001CB180:arg1>0x2c */
struct Obj_001CB0A0_a1_2C {
    f32 unk_0; /* 0x0 */
    f32 unk_4; /* 0x4 */
    f32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
    u8 pad_18[0x150];
    s32 unk_168; /* 0x168 */
};
typedef char dbz_size_check_Obj_001CB0A0_a1_2C[1 - 2 * (sizeof(Obj_001CB0A0_a1_2C) != 0x16c)];


f32 length_xyz();

s32 FUN_001cb120(s32 arg0, Obj_001CB0A0_a1 *arg1)
{
  f32 sp20[4];
  f32 new_var3;
  Obj_001CB0A0_a1_2C *temp_v1;
  f32 new_var2;
  f32 new_var;
  temp_v1 = arg1->unk_2C;
  new_var3 = temp_v1->unk_0;
  new_var = temp_v1->unk_4;
  new_var2 = new_var3;
  sp20[0] = temp_v1->unk_8;
  sp20[3] = 1.0f;
  sp20[1] = new_var;
  sp20[2] = new_var2;
  arg1->unk_40 = length_xyz(sp20);
  return 1;
}



