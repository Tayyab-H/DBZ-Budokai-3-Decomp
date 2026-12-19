#include "m2c_prelude.h"

extern s32 D_0046FDFC;
extern u8 *D_00470570;

s32 find_character_animation_scale_key_index(s32 arg0)
{
  s32 new_var;
  s32 new_var2;
  s32 var_v0;
  var_v0 = 0;
  new_var = D_0046FDFC;
  if (0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))))
  {
    loop_2:
    if ((*((s8 *) (((s8 *) (new_var + var_v0)) + 0xCA0))) == (new_var2 = arg0))
    {
      return var_v0;
    }

    var_v0 += 1;
    if (var_v0 >= (*((s32 *) (((s8 *) D_00470570) + 0x88D8))))
    {
      goto block_6;
    }
    goto loop_2;
  }
  block_6:
  return -1;

}


