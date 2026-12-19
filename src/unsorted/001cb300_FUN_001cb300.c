#include "m2c_prelude.h"

M2C_UNK FUN_001e2510();
typedef struct {
    u8 prefix[0x8934];
    u8 *entity[4];
} AnimationGlobals;

extern AnimationGlobals *D_00470570;

s32 FUN_001cb300(u8 *arg0, u8 *arg1)
{
  s32 var_a0;
  s32 temp_s0;
  u8 *temp_s1;
  u8 *temp_v1;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_s0 = *((s32 *) (((s8 *) temp_v1) + 0));
  temp_s1 = D_00470570->entity[*(s32 *)(temp_v1 + 4)];
  FUN_001e2510(temp_s1);
  var_a0 = 0;
  if (temp_s0 != 0)
  {
    var_a0 = (*((s32 *) (((s8 *) temp_s1) + 0x1350))) + 1;
  }
  *((s16 *) (((u8 *)D_00470570) + 0x8952)) = var_a0;
  return 1;
}



