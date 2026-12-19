#include "m2c_prelude.h"
typedef struct Obj_00280730_a0 Obj_00280730_a0;
typedef struct Obj_00280730_a0_8 Obj_00280730_a0_8;

/* 0x28 bytes; used by 1 functions; e.g. arg:00280730:arg0 */
struct Obj_00280730_a0 {
    u8 pad_0[0x8];
    Obj_00280730_a0_8 * unk_8; /* 0x8 */
    u8 pad_C[0x10];
    f32 unk_1C; /* 0x1c */
    f32 unk_20; /* 0x20 */
    f32 unk_24; /* 0x24 */
};
typedef char dbz_size_check_Obj_00280730_a0[1 - 2 * (sizeof(Obj_00280730_a0) != 0x28)];

/* 0x5c bytes; used by 1 functions; e.g. arg:00280730:arg0>0x8 */
struct Obj_00280730_a0_8 {
    u8 pad_0[0x50];
    f32 unk_50; /* 0x50 */
    f32 unk_54; /* 0x54 */
    f32 unk_58; /* 0x58 */
};
typedef char dbz_size_check_Obj_00280730_a0_8[1 - 2 * (sizeof(Obj_00280730_a0_8) != 0x5c)];


M2C_UNK append_render_queue_record();
extern f32 D_004703BC;

void FUN_00280730(Obj_00280730_a0 *arg0, s32 arg1)
{
  f32 new_var;
  float new_var2;
  Obj_00280730_a0_8 *temp_v0;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f3;
  temp_f3 = arg0->unk_24;
  temp_v0 = arg0->unk_8;
  new_var2 = 0.0f;
  if (temp_f3 != new_var2)
  {
    arg0->unk_1C += temp_f3 * D_004703BC;
    if (!(arg0->unk_24 <= new_var2))
    {
      temp_f1 = arg0->unk_20;
      if (!(arg0->unk_1C <= temp_f1))
      {
        arg0->unk_1C = temp_f1;
        arg0->unk_24 = new_var2;
      }
    }
    else
    {
      temp_f1_2 = arg0->unk_20;
      if (arg0->unk_1C < temp_f1_2)
      {
        arg0->unk_1C = temp_f1_2;
        arg0->unk_24 = new_var2;
      }
    }
  }
  temp_v0->unk_50 = arg0->unk_1C;
  temp_v0->unk_54 = arg0->unk_1C;
  temp_v0->unk_58 = arg0->unk_1C;
  append_render_queue_record(arg0->unk_8);
}


