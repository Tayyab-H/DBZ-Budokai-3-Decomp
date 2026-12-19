#include "m2c_prelude.h"

extern u8 *D_004708CC;

s32 FUN_0029ef70(void)
{
  s16 temp_a0;
  s32 temp_a2;
  s32 temp_a2_2;
  s32 temp_a3;
  s32 var_a0;
  s32 var_a0_2;
  s32 var_a2;
  s8 *new_var;
  u8 *var_v1;
  u8 *var_v1_2;
  u8 *var_v1_3;
  new_var = (s8 *) D_004708CC;
  ;
  temp_a3 = *((s32 *) (new_var + 0x30));
  var_a2 = 0;
  if (0 < (*((s32 *) (new_var + 4))))
  {
    var_v1 = (unsigned char *) (*((s32 *) ((*((s32 *) (new_var + 0x44))) + (temp_a3 * 4))));
    loop_2:
    if ((*((s32 *) (((s8 *) var_v1) + 0x14))) < 3)
    {
      return 1;
    }

    var_a2 += 1;
    var_v1 += 0xE0;
    if (var_a2 >= (*((s32 *) (new_var + 4))))
    {
      goto block_5;
    }
    goto loop_2;
  }
  block_5:
  temp_a2 = *((s32 *) (((s8 *) D_004708CC) + 8));

  var_a0 = 1;
  if (temp_a2 > (2 - 1))
  {
    var_v1_2 = (unsigned char *) ((*((s32 *) ((*((s32 *) (new_var + 0x48))) + (temp_a3 * 4)))) + 0x20);
    loop_7:
    if ((*((s32 *) (((s8 *) var_v1_2) + 0x14))) < 3)
    {
      return 1;
    }

    var_a0 += 1;
    var_v1_2 += 0x20;
    if (var_a0 >= temp_a2)
    {
      goto block_10;
    }
    goto loop_7;
  }
  block_10:
  temp_a2_2 = *((s32 *) (((s8 *) D_004708CC) + 0xC));

  var_a0_2 = 0;
  if (0 < (*((s32 *) (new_var + 0xC))))
  {
    var_v1_3 = (unsigned char *) (*((s32 *) ((*((s32 *) (new_var + 0x4C))) + (temp_a3 * 4))));
    loop_12:
    if ((*((s32 *) (((s8 *) var_v1_3) + 0x18))) < 3)
    {
      return 1;
    }

    var_a0_2 += 1;
    var_v1_3 += 0x2C;
    if (var_a0_2 >= temp_a2_2)
    {
      goto block_15;
    }
    goto loop_12;
  }
  block_15:
  return 0;

}

