#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_001e91d0 (.L001E9240). */

s32 FUN_00235a90();
s32 lookup_animation_hyper_mode_mask();
extern void *D_00470570;

s32 FUN_001e91d0(void *arg0)
{
  void *new_var;
  if ((*((s8 *) (((s8 *) arg0) + 0x1FF8))) < 2)
  {
    return 0;
  }
  if ((*((s16 *) (((s8 *) D_00470570) + 0x7E2))) != 4)
  {
    new_var = arg0;
    goto block_8;
  }
  if (lookup_animation_hyper_mode_mask() & 0x100000)
  {
    return 0;
  }
  new_var = arg0;
  block_8:
  return FUN_00235a90(new_var);

}

