#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
M2C_UNK release_pool_block();
extern s32 D_0047062C;
extern s32 D_0051C770[];

void FUN_001f1c30(void *arg0)
{
  s32 *var_v1;
  s32 var_a0;
  void *temp_s0;
  temp_s0 = ((u8 *) arg0) + 0x30;
  FUN_00208f70(*((s32 *) (((s8 *) arg0) + 0x40)));
  var_v1 = (s32 *) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0x10)))) + 0x38);
  if ((*var_v1) < 0)
  {
    var_a0 = 0;
    var_v1 = D_0051C770;
    loop_2:
    if (((void *) (*var_v1)) == arg0)
    {
      *((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x28)))) + 0x24)) = (void *) (*((void **) (((s8 *) arg0) + 0x24)));
      *((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x24)))) + 0x28)) = (void *) (*((void **) (((s8 *) arg0) + 0x28)));
      D_0051C770[var_a0] = 0;
      D_0047062C -= 1;
    }
    else
    {
      var_a0 += 1;
      var_v1 += 1;
      if (var_a0 < 0x100)
      {
        goto loop_2;
      }
    }

    release_pool_block(*((s32 *) (((s8 *) temp_s0) + 0xC)));
  }
}

