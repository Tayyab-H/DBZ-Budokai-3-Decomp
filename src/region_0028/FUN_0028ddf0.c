#include "m2c_prelude.h"

extern f32 D_00470884;
extern s32 D_00470894;

typedef struct { s32 pad[7]; s32 field1c; } S_28ddf0;

void FUN_0028ddf0(void *arg0)
{
  S_28ddf0 *p = (S_28ddf0 *) arg0;
  s32 var_v1;
  if (D_00470884 == 1.0f)
  {
    if (D_00470894 == 0)
      var_v1 = 0;
    else
      var_v1 = D_00470894;
    p->field1c = var_v1;
  }
}

