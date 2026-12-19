#include "m2c_prelude.h"

extern s32 D_0046FE4C;
extern s32 D_00470570;

s32 FUN_00246ca0(s32 arg0, s32 arg1)
{
  s32 var_a1;
  u8 *temp_a2;
  var_a1 = arg1;
  temp_a2 = (unsigned char *) ((D_00470570 + (arg0 * 0x2020)) + 0x830);
  if (var_a1 < 0)
  {
    if ((*((s32 *) (((s8 *) temp_a2) + 0x1CFC))) == 0x23)
    {
      if ((*((s32 *) (((s8 *) temp_a2) + 0xBA4))) != 0)
      {
        var_a1 = 1;
      }
      else
      {
        var_a1 = 0;
      }
    }
    else
    {
      var_a1 = 0;
    }
  }
  return ((D_0046FE4C + (arg0 * 0x480)) + (var_a1 * 0x220)) + 0x50;
}

