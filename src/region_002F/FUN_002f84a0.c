#include "wheel_position.h"
void FUN_002f84a0(u8 *arg0, s16 arg1)
{
  s32 new_var3[2];
  s8 temp_a0;
  u8 *new_var2[2];
  u8 **new_var;
  int new_var4;
  s32 count;
  s32 var_s1;
  u8 *var_t0;
  var_t0 = 0;
  temp_a0 = *((s8 *) (arg0 + 0xC));
  new_var3[0] = 0;
  new_var = (u8 **) (arg0 + 0x34);
  if (0 < temp_a0)
  {
    new_var2[0] = arg0;
    loop_2:
    if ((*((s8 *) (new_var2[0] + 0x3A))) == arg1)
    {
      var_t0 = (arg0 + (new_var3[0] * 0x1C)) + 0x38;
    }
    else
    {
      new_var3[0]++;
      new_var2[0] += 0x1C;
      if (new_var3[0] < temp_a0)
      {
        goto loop_2;
      }
    }

  }
  if (var_t0)
  {
    *((u8 **) (arg0 + 0x34)) = var_t0;
    var_s1 = 0;
    new_var4 = -(*((s8 *) (var_t0 + 0xC)));
    count = *((s8 *) (arg0 + 0xC));
    new_var3[1] = new_var4;
    if (0 < count)
    {
      new_var2[1] = arg0;
      do
      {
        new_var4 = (*((s8 *) (new_var2[1] + 0x44))) + new_var3[1];
        *((s8 *) (new_var2[1] + 0x44)) = (count + new_var4) % count;
        *((s32 *) (new_var2[1] + 0x48)) = *((s32 *) ((arg0 + ((*((s8 *) (new_var2[1] + 0x44))) * 8)) + 0x480));
        *((s16 *) (new_var2[1] + 0x46)) = 0;
        *((s8 *) (new_var2[1] + 0x45)) = *((s16 *) ((arg0 + ((*((s8 *) (new_var2[1] + 0x44))) * 8)) + 0x47E));
        FUN_002f8860((WheelPosition *)(new_var2[1] + 0x38), *((s8 *) (arg0 + 9)));
        count = *((s8 *) (arg0 + 0xC));
        var_s1++;
        new_var2[1] += 0x1C;
      }
      while (var_s1 < count);
    }
    *((s32 *) (arg0 + 0x20)) = 0;
  }
}


