#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();

void insert_character_state_record_by_unsigned_key(u8 *arg0, u8 *arg1)
{
  s32 var_s2;
  s32 var_s1;
  s32 var_v1;
  u8 *var_a1;
  u8 *var_s0;
  s8 *new_var;
  if (!((*((f32 *) (((s8 *) arg1) + 0))) <= 0.0f))
  {
    var_s2 = 0;
    var_a1 = arg0;
    loop_2:
    if (((u32) (*((u32 *) (((s8 *) arg1) + 4)))) >= ((u32) (*((u32 *) (((s8 *) var_a1) + 0x1874)))))
    {
      var_s2 += 1;
      var_a1 += 0x10;
      if (var_s2 < 2)
      {
        goto loop_2;
      }
    }

    var_s1 = var_s2 + 1;
    if (var_s2 != 2)
    {
      new_var = (s8 *) arg0;
      if (var_s1 < 2)
      {
        var_s0 = arg0 + (var_s1 * 0x10);
        do
        {
          memcpy_00125740(var_s0 + 0x1870, (arg0 + ((var_s1 - 1) * 0x10)) + 0x1870, 0x10);
          var_s1 += 1;
          var_s0 += 0x10;
        }
        while (var_s1 < 2);
      }
      memcpy_00125740((arg0 + (var_s2 * 0x10)) + 0x1870, arg1, 0x10);
      *((s32 *) (new_var + 0x186C)) += 1;
      var_v1 = *((s32 *) (new_var + 0x186C));
      *((s32 *) (new_var + 0x186C)) = var_v1 < 2 ? var_v1 : 2;
    }
  }
}


