#include "m2c_prelude.h"

M2C_UNK FUN_002bdf50();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_0047011C;

void FUN_002be710(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x14));
  switch (temp_a0)
  {
    case 0:
      temp_a0_2 = *((s32 *) (((s8 *) D_0047011C) + 0x1B4));
      if (temp_a0_2 != 0)
    {
      set_record_word_0x38_to_minus_one(temp_a0_2);
      *((s32 *) (((s8 *) D_0047011C) + 0x1B4)) = 0;
    }
      *((s16 *) (((s8 *) arg0) + 0x2A)) = 0xE;
      *((s16 *) (((s8 *) arg0) + 0x2C)) = 0;
      *((s32 *) (((s8 *) arg0) + 0x24)) = 0x400010;
      FUN_002bdf50(D_0047011C + 0x1B4, arg0);
      return;

    case 1:
      temp_a0_3 = *((s32 *) (((s8 *) D_0047011C) + 0x1B4));
      if (temp_a0_3 != 0)
    {
      set_record_word_0x38_to_minus_one(temp_a0_3);
      *((s32 *) (((s8 *) D_0047011C) + 0x1B4)) = 0;
    }

  }

  return;
}

