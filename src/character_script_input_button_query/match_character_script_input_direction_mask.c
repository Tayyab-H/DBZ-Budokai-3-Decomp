#include "m2c_prelude.h"

s32 match_character_script_input_direction_mask(u8 *arg0, s64 arg1)
{
  s16 temp_a1;
  s16 temp_v1_2;
  s16 temp_v1_3;
  s16 temp_v1_4;
  s16 temp_v1_5;
  s32 temp_v1;
  temp_v1_2 = arg1;
  temp_v1 = (s32) temp_v1_2;
  switch (temp_v1)
  {
    case 0x10:
      if ((*((s16 *) (((s8 *) arg0) + 0x42C))) == 1)
    {
      return 1;
    }
      goto block_53;

    case 0x20:
      if ((*((s16 *) (((s8 *) arg0) + 0x42E))) == 1)
    {
      return 1;
    }
      goto block_53;

    case 0x40:
      if ((*((s16 *) (((s8 *) arg0) + 0x432))) == 1)
    {
      return 1;
    }
      goto block_53;

    case 0x80:
      if ((*((s16 *) (((s8 *) arg0) + 0x430))) == 1)
    {
      return 1;
    }
      goto block_53;

    case 0x30:
      temp_a1 = *((s16 *) (((s8 *) arg0) + 0x42C));
      if (temp_a1 == 1)
    {
      temp_v1_2 = *((s16 *) (((s8 *) arg0) + 0x42E));
      if ((temp_v1_2 > 0) && (temp_v1_2 < 5))
      {
        return 1;
      }
    }
      if ((((*((s16 *) (((s8 *) arg0) + 0x42E))) == 1) && (temp_a1 > 0)) && (temp_a1 < 5))
    {
      return 1;
    }
      goto block_53;

    case 0x90:
      temp_a1 = *((s16 *) (((s8 *) arg0) + 0x42C));
      if (temp_a1 == 1)
    {
      temp_v1_3 = *((s16 *) (((s8 *) arg0) + 0x432));
      if ((temp_v1_3 > 0) && (temp_v1_3 < 5))
      {
        return 1;
      }
    }
      if ((((*((s16 *) (((s8 *) arg0) + 0x432))) == 1) && (temp_a1 > 0)) && (temp_a1 < 5))
    {
      return 1;
    }
      goto block_53;

    case 0x60:
      temp_a1 = *((s16 *) (((s8 *) arg0) + 0x430));
      if (temp_a1 == 1)
    {
      temp_v1_4 = *((s16 *) (((s8 *) arg0) + 0x42E));
      if ((temp_v1_4 > 0) && (temp_v1_4 < 5))
      {
        return 1;
      }
    }
      if ((((*((s16 *) (((s8 *) arg0) + 0x42E))) == 1) && (temp_a1 > 0)) && (temp_a1 < 5))
    {
      return 1;
    }
      goto block_53;

    case 0xC0:
      temp_a1 = *((s16 *) (((s8 *) arg0) + 0x430));
      if (temp_a1 == 1)
    {
      temp_v1_5 = *((s16 *) (((s8 *) arg0) + 0x432));
      if ((temp_v1_5 > 0) && (temp_v1_5 < 5))
      {
        return 1;
      }
    }
      if ((((*((s16 *) (((s8 *) arg0) + 0x432))) == 1) && (temp_a1 > 0)) && (temp_a1 < 5))
    {
      return 1;
    }
      goto block_53;

    default:
      goto block_53;

  }

  block_53:
  return 0;

}

