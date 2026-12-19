#include "m2c_prelude.h"
typedef struct Obj_0027F8B0_a0 Obj_0027F8B0_a0;
typedef struct Obj_0027F8B0_a0_38 Obj_0027F8B0_a0_38;

/* 0x3c bytes; used by 1 functions; e.g. arg:0027F8B0:arg0 */
struct Obj_0027F8B0_a0 {
    u8 pad_0[0x34];
    s8 unk_34; /* 0x34 */
    s8 unk_35; /* 0x35 */
    u8 pad_36[0x2];
    Obj_0027F8B0_a0_38 * unk_38; /* 0x38 */
};
typedef char dbz_size_check_Obj_0027F8B0_a0[1 - 2 * (sizeof(Obj_0027F8B0_a0) != 0x3c)];

/* 0x44 bytes; used by 1 functions; e.g. arg:0027F8B0:arg0>0x38 */
struct Obj_0027F8B0_a0_38 {
    s32 unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    u8 pad_8[0x30];
    s8 * unk_38; /* 0x38 */
    u8 pad_3C[0x4];
    f32 unk_40; /* 0x40 */
};
typedef char dbz_size_check_Obj_0027F8B0_a0_38[1 - 2 * (sizeof(Obj_0027F8B0_a0_38) != 0x44)];


/* Warning: missing "jr $ra" in last block of FUN_0027f8b0 (.L0027F9D8). */

M2C_UNK FUN_00269820();
s64 FUN_0027dab0();
M2C_UNK FUN_0027e120();
M2C_UNK FUN_0027ea60();
M2C_UNK FUN_002804a0();
M2C_UNK FUN_002b9790();
M2C_UNK append_render_queue_record();
extern f32 D_004703BC;

void FUN_0027f8b0(Obj_0027F8B0_a0 *arg0)
{
  s8 *new_var;
  Obj_0027F8B0_a0_38 *temp_s0;
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s8 temp_v1;
  temp_s0 = arg0->unk_38;
  temp_f1 = temp_s0->unk_40;
  new_var = (s8 *) (((u8 *) arg0) + 0x30);
  if (!(temp_f1 <= 0.0f))
  {
    temp_s0->unk_40 = temp_f1 - D_004703BC;
    FUN_0027ea60(temp_s0);
    *((f32 *) (((s8 *) temp_s0->unk_38) + 0x5C)) = (f32) ((60.0f - temp_s0->unk_40) / 60.0f);
    append_render_queue_record(temp_s0->unk_38);
    return;
  }
  if (((((s64) (FUN_0027dab0(temp_s0->unk_0) << 0x38)) >> 0x38) == 7) && ((((s64) (FUN_0027dab0(temp_s0->unk_4) << 0x38)) >> 0x38) == 7))
  {
    s8 *temp_s1 = new_var;
    temp_v1 = temp_s1[4];
    switch (temp_v1)
    {
      case 0:
        FUN_00269820(0, temp_s1[5]);
        break;

      case 1:
        FUN_002b9790(0, 0);
        break;

    }

    temp_a0 = temp_s0->unk_0;
    if (temp_a0 != 0)
    {
      FUN_0027e120(temp_a0);
      temp_s0->unk_0 = 0;
    }
    temp_a0_2 = temp_s0->unk_4;
    if (temp_a0_2 != 0)
    {
      FUN_0027e120(temp_a0_2);
      temp_s0->unk_4 = 0;
    }
    FUN_002804a0();
  }
}

