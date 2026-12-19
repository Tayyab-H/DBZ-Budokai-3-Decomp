#include "m2c_prelude.h"

s32 get_scene_runtime_mode();

void FUN_002b2d00(void *arg0)
{
  s8 *new_var;
  if (get_scene_runtime_mode() == 6)
  {
    s32 var_v1;
    var_v1 = *((s32 *) (((s8 *) arg0) + 0x34));
    new_var = ((s8 *) arg0) + 0x30;
    if (var_v1 == 0)
    {
      var_v1 = 0;
    }
    *((s32 *) (((s8 *) arg0) + 0x1C)) = var_v1;
    *((s32 *) (new_var + 4)) = 0;
  }
}


