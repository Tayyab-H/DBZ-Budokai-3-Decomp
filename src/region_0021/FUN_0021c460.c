#include "m2c_prelude.h"

extern s32 D_0046FDFC;

s32 FUN_0021c460(s32 arg0)
{
  s8 *new_var;
  s16 temp_a0;
  s8 *new_var2;
  s16 temp_v1;
  s32 temp_v1_2;
  u8 *temp_a1;
  new_var = (s8 *) (D_0046FDFC + (arg0 * 0x190));
  temp_a1 = (unsigned char *) (D_0046FDFC + ((arg0 ^ 1) * 0x190));
  if (arg0 == (-1))
  {
    temp_a1 = (s16 *) (((s8 *) temp_a1) + 0x3E);
    return -1;
  }
  new_var2 = (s8 *) temp_a1;
  temp_a0 = *((s16 *) (new_var + 0x3E));
  if (temp_a0 == (-1))
  {
    return -1;
  }
  if (temp_a0 & 1)
  {
    temp_v1 = *((s16 *) (new_var2 + 0x3E));
    temp_v1_2 = temp_v1;
    if (temp_v1_2 != (-1))
    {
      if (!(temp_v1 & 1))
      {
        goto block_9;
      }
      goto block_13;
    }
    block_9:
    return 1;

  }
  temp_v1_2 = (s32) (*((s16 *) (new_var2 + 0x3E)));
  if ((temp_v1_2 == (-1)) || (temp_v1_2 & 1))
  {
    return 0;
  }
  block_13:
  if (temp_a0 < temp_v1_2)
  {
    return 0;
  }

  return 1;
}

