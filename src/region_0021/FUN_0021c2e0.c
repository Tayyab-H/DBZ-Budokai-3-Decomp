#include "m2c_prelude.h"

extern u8 *D_0046FDFC;
extern u8 *D_00470570;

s32 FUN_0021c2e0(s32 arg0)
{
  s32 var_v0;
  u8 *var_a2;
  if (arg0 == (-1))
  {
    return -1;
  }
  var_v0 = 0;
  if (0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))))
  {
    var_a2 = D_0046FDFC;
    loop_5:
    if (arg0 == (*((s16 *) (((s8 *) var_a2) + 0x3E))))
    {
      return var_v0;
    }

    var_v0 += 1;
    var_a2 += 0x190;
    if (var_v0 >= (*((s32 *) (((s8 *) D_00470570) + 0x88D8))))
    {
      goto block_10;
    }
    goto loop_5;
  }
  block_10:
  return -1;

}

