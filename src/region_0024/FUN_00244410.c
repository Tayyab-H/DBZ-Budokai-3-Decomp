#include "m2c_prelude.h"

s32 create_ordered_resource_record_with_children();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_0046FE4C;
extern u8 *D_0058D3CC[];

void FUN_00244410(u8 *arg0, s32 arg1)
{
  s32 temp_a0;
  s32 temp_s1;
  u8 *temp_a2;
  u8 *temp_a1;
  u8 *temp_s0;
  u8 *temp_v0;
  temp_s1 = *((s32 *) (((s8 *) arg0) + 0x1350));
  temp_v0 = (unsigned char *) (D_0046FE4C + (temp_s1 * 0x480));
  temp_a0 = *((s32 *) (((s8 *) temp_v0) + 0x40));
  temp_s0 = temp_v0 + 0x10;
  if (temp_a0 != 0)
  {
    set_record_word_0x38_to_minus_one(temp_a0);
    *((s32 *) (((s8 *) temp_s0) + 0x30)) = 0;
  }
  temp_a2 = *((u8 **) (((s8 *) (D_0058D3CC[0] + (*((s32 *) (((s8 *) D_0058D3CC[0]) + 0xC))))) + 0x24));
  temp_a1 = *((u8 **) (((s8 *) temp_a2) + 0x28));
  *((s32 *) (((s8 *) temp_a2) + 0xA4)) = (s32) (((*((s32 *) (((s8 *) arg0) + 0xBA4))) * 2) + 0x1A);
  *((s32 *) (((s8 *) temp_a1) + 0xA4)) = (s32) (((*((s32 *) (((s8 *) arg0) + 0xBA4))) * 2) + 0x1A);
  switch (arg1)
  {
    case 34:

    case 33:
      *((s32 *) (((s8 *) temp_a2) + 0x5C)) = 0x41700000;
      *((s32 *) (((s8 *) temp_a2) + 0xA0)) = 0;
      *((s32 *) (((s8 *) temp_a1) + 0x5C)) = 0x40E00000;
      *((s32 *) (((s8 *) temp_a1) + 0xA0)) = 1;
      break;

    case 35:
      *((s32 *) (((s8 *) temp_a2) + 0x5C)) = 0x41B00000;
      *((s32 *) (((s8 *) temp_a2) + 0xA0)) = 0;
      *((s32 *) (((s8 *) temp_a1) + 0x5C)) = 0x41800000;
      *((s32 *) (((s8 *) temp_a1) + 0xA0)) = 1;
      break;

    case 36:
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

  *((s32 *) (((s8 *) temp_s0) + 0x30)) = create_ordered_resource_record_with_children(D_0058D3CC[0], temp_s1 ? 0x04000020 : 0x04000010, 0);
}





