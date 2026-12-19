#include "m2c_prelude.h"

typedef struct {
    u8 prefix[0x8934];
    u8 *entity[4];
} AnimationGlobals;

extern AnimationGlobals *D_00470570;

s32 FUN_001cbdf0(void *arg0, void *arg1)
{
  unsigned int new_var2[2];
  void *temp_v0;
  void *temp_v1;
  (void) arg0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var2[1] = *((s32 *) (((s8 *) temp_v0) + 0));
  new_var2[0] = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_v1 = D_00470570->entity[new_var2[0]];
  if (new_var2[0] == 0)
  {
    if ((*((s8 *) (((s8 *) temp_v1) + 0xCC3))) == 0)
    {
      return 1;
    }
    *((s8 *) (((s8 *) temp_v1) + 0x201E)) = (s8) (new_var2[1] + 1);
    goto block_9;
  }
  if ((*((s8 *) (((s8 *) (*((void **) (((s8 *) temp_v1) + 0x1354)))) + 0xCC3))) == 0)
  {
    return 1;
  }
  *((s8 *) (((s8 *) temp_v1) + 0x201E)) = (s8) (-(new_var2[1] + 1));
  block_9:
  return 1;

}

