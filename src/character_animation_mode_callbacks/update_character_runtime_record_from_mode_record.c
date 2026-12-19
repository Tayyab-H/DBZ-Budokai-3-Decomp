#include "m2c_prelude.h"

M2C_UNK FUN_00240f40();
M2C_UNK FUN_00241500();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_0046FE44;

void update_character_runtime_record_from_mode_record(u8 *arg0)
{
  s32 temp_a0;
  unsigned long new_var;
  s32 temp_a0_2;
  s32 temp_a0_3;
  int temp_s1;
  u8 *temp_s0_2;
  temp_s0_2 = (s8 *) arg0;
  temp_a0 = *((s64 *) (temp_s0_2 + 0x14));
  if (temp_a0 != 0)
  {
    temp_s1 = *((s32 *) (temp_s0_2 + 0x10));
    temp_s0_2 = (unsigned char *) (D_0046FE44 + (temp_s1 << 7));
    FUN_00240f40(temp_s1, 3);
    temp_a0 = *((s32 *) (temp_s0_2 + 0x4C));
    if (temp_a0 != 0)
    {
      set_record_word_0x38_to_minus_one(temp_a0);
      *((s32 *) (((s8 *) temp_s0_2) + 0x4C)) = 0;
    }
    *((s8 *) (((s8 *) temp_s0_2) + 0x3E)) = (s8) (*((s8 *) (((s8 *) temp_s0_2) + 0x39)));
    *((s8 *) (((s8 *) temp_s0_2) + 0x3F)) = (s8) (*((s8 *) (((s8 *) temp_s0_2) + 0x3B)));
    FUN_00241500(temp_s1, 1);
    return;
  }
  temp_a0_2 = *((s32 *) (temp_s0_2 + 0x10));
  temp_s0_2 = (unsigned char *) (D_0046FE44 + (temp_a0_2 << 7));
  FUN_00240f40(temp_a0_2, 3);
  temp_a0_3 = *((s32 *) (((s8 *) temp_s0_2) + 0x4C));
  new_var = 0x4C;
  if (temp_a0_3 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0_3);
    *((s32 *) (((s8 *) temp_s0_2) + new_var)) = 0;
  }
  *((s8 *) (((s8 *) temp_s0_2) + 0x3E)) = (s8) (*((s8 *) (((s8 *) temp_s0_2) + 0x39)));
  *((s8 *) (((s8 *) temp_s0_2) + 0x3F)) = (s8) (*((s8 *) (((s8 *) temp_s0_2) + 0x3B)));
}

