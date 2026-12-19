#include "m2c_prelude.h"

extern void FUN_002e3a50();

void FUN_002e3e30(u8 *arg0)
{
  s8 *new_var;
  M2C_UNK *var_v1;
  s32 var_a3;
  u8 **temp_t0;
  u8 **var_a2;
  u8 *temp_v1;
  u8 *temp_v1_2;
  u8 **new_var2;
  u8 *temp_v1_3;
  u8 *temp_v1_4;
  temp_t0 = arg0 + 0x30;
  var_a3 = 0;
  var_a2 = temp_t0;
  loop_1:
  temp_v1 = *var_a2;

  if ((temp_v1 == ((void *) 0)) || ((*((s16 *) (((s8 *) temp_v1) + 4))) == 3))
  {
    var_a3 += 1;
    var_a2 += 1;
    new_var2 = &(*((u8 **) (((s8 *) arg0) + 0x30)));
    if (var_a3 >= 3)
    {
      new_var = (s8 *) temp_t0;
      temp_v1_2 = *new_var2;
      if (temp_v1_2 != ((void *) 0))
      {
        *((s32 *) (((s8 *) temp_t0) + 0xC)) = (s32) (*((s32 *) (((s8 *) temp_v1_2) + 0x54)));
      }
      temp_v1_3 = *((u8 **) (((s8 *) temp_t0) + 4));
      if (temp_v1_3 != ((void *) 0))
      {
        *((s32 *) (((s8 *) temp_t0) + 0x10)) = (s32) (*((s32 *) (((s8 *) temp_v1_3) + 0x54)));
      }
      temp_v1_4 = *((u8 **) (new_var + 8));
      if (temp_v1_4 != ((void *) 0))
      {
        *((s32 *) (((s8 *) temp_t0) + 0x14)) = (s32) (*((s32 *) (((s8 *) temp_v1_4) + 0x54)));
      }
      var_v1 = &FUN_002e3a50;
      *((M2C_UNK **)(arg0 + 0x1C)) = var_v1 == 0 ? 0 : var_v1;
    }
    else
    {
      goto loop_1;
    }
  }
}



