#include "m2c_prelude.h"

extern void *D_004708CC;

void FUN_002a0750(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s8 *new_var;
  s32 var_t0;
  u8 *temp_v1;
  var_t0 = 0;
  if (0 < (*((s32 *) (((s8 *) D_004708CC) + 0))))
  {
    new_var = (s8 *) D_004708CC;
    do
    {
      var_t0 += 1;
      temp_v1 = ((u8 *) (*((s32 *) (new_var + 0x58)))) + (arg0 * 0x30);
      *((s32 *) (((s8 *) temp_v1) + 0x18)) = arg1;
      *((s32 *) (((s8 *) temp_v1) + 0x1C)) = arg2;
      *((s32 *) (((s8 *) temp_v1) + 0x20)) = arg3;
    }
    while (var_t0 < (*((s32 *) (new_var + 0))));
  }
}

