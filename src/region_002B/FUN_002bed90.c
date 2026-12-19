#include "m2c_prelude.h"

s32 create_ordered_resource_record_with_children();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_0046FE44;
extern u8 *D_0047011C;
extern u8 *D_005BD1A0[];

void FUN_002bed90(s32 arg0)
{
  s32 temp_a0;
  u8 *temp_a2;
  u8 *temp_a1;
  s8 *new_var;
  u8 *temp_s0;
  temp_a0 = *((s32 *) (((s8 *) D_0047011C) + 0x1A4));
  temp_s0 = D_0046FE44;
  if (temp_a0 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0);
    *((s32 *) (((s8 *) D_0047011C) + 0x1A4)) = 0;
  }
  temp_a2 = *((u8 **) (((s8 *) (D_005BD1A0[0] + (*((s32 *) (((s8 *) D_005BD1A0[0]) + 0xC))))) + 0x24));
  temp_a1 = *((u8 **) (((s8 *) temp_a2) + 0x28));
  *((s32 *) (((s8 *) temp_a2) + 0xA4)) = (s32) (((*((s16 *) (((s8 *) temp_s0) + 0x34))) * 2) + 0x1A);
  *((s32 *) (((s8 *) temp_a1) + 0xA4)) = (s32) (((*((s16 *) (((s8 *) temp_s0) + 0x34))) * 2) + 0x1A);
  switch (arg0)
  {
    case 16:

    case 15:
      *((s32 *) (((s8 *) temp_a2) + 0x5C)) = 0x41700000;
      *((s32 *) (((s8 *) temp_a2) + 0xA0)) = 0;
      *((s32 *) (((s8 *) temp_a1) + 0x5C)) = 0x40E00000;
      *((s32 *) (((s8 *) temp_a1) + 0xA0)) = 1;
      break;

    case 17:
      *((s32 *) (((s8 *) temp_a2) + 0x5C)) = 0x41B00000;
      *((s32 *) (((s8 *) temp_a2) + 0xA0)) = 0;
      *((s32 *) (((s8 *) temp_a1) + 0x5C)) = 0x41800000;
      *((s32 *) (((s8 *) temp_a1) + 0xA0)) = 1;
      break;

    case 18:
      *((s32 *) (((s8 *) temp_a2) + 0x5C)) = 0x41A00000;
      *((s32 *) (((s8 *) temp_a2) + 0xA0)) = 0;
      *((s32 *) (((s8 *) temp_a1) + 0x5C)) = 0x41400000;
      *((s32 *) (((s8 *) temp_a1) + 0xA0)) = 2;
      break;

    default:
      *((s32 *) (((s8 *) temp_a2) + 0x5C)) = 0;
      *((s32 *) (((s8 *) temp_a2) + 0xA0)) = 0;
      *((s32 *) (((s8 *) temp_a1) + 0x5C)) = 0;
      *((s32 *) (((s8 *) temp_a1) + 0xA0)) = 1;
      break;

  }

  temp_a0 = create_ordered_resource_record_with_children(D_005BD1A0[0], 0x400020, 0);
  new_var = (s8 *) D_0047011C;
  *((s32 *) (new_var + 0x1A4)) = temp_a0;
}

