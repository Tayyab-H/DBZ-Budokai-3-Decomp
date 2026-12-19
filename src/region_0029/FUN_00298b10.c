#include "m2c_prelude.h"
extern s32 D_005AA604[];
void FUN_00298b10(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s8 *var_t1 = (s8 *) ((*D_005AA604) + 0x80);
  s32 var_t0 = 0;
  for (;;)
  {
    if ((*((s32 *) var_t1)) == arg0)
    {
      if (var_t1)
      {
        break;
      }
      else
      {
        break;
      }
    }
    var_t0++;
    var_t1 += 0x40;
    if (var_t0 >= 0x40)
    {
      var_t1 = 0;
      break;
    }
  }

  if (var_t1)
  {
    *((s32 *) (var_t1 + 0x20)) = arg1;
    *((s32 *) (var_t1 + 0x24)) = arg2;
    *((s32 *) (var_t1 + 0x28)) = arg3;
  }
}

