#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00235a90 (.L00235B50). */

s32 update_character_resource_action_mode();
extern u8 *D_00470570;
extern u8 D_0058BBB0[];

s32 FUN_00235a90(u8 *arg0)
{
  f32 temp_f0;
  f32 temp_f2;
  s8 *new_var;
  s32 temp_a2;
  s8 temp_v1;
  u8 *temp_a1;
  temp_a2 = *((s32 *) (((s8 *) arg0) + 0x1350));
  temp_a1 = D_0058BBB0 + (temp_a2 * 0xC0);
  if ((*((s8 *) (((s8 *) temp_a1) + 0x42))) == (-1))
  {
    return update_character_resource_action_mode(arg0);
  }
  new_var = (s8 *) temp_a1;
  temp_f2 = *((f32 *) (new_var + 0x48));
  if (!(temp_f2 <= 0.0f))
  {
    temp_f0 = temp_f2 - (*((f32 *) (((s8 *) D_00470570) + 0x88F0)));
    *((f32 *) (new_var + 0x48)) = temp_f0;
    if (!(temp_f0 <= 0.0f))
    {
      return 1;
    }
    *((f32 *) (new_var + 0x48)) = 0.0f;
    goto block_7;
  }
  block_7:
  temp_v1 = *(*((s8 **) (new_var + 0x44)));

  if ((temp_v1 != 0x2F) && (temp_v1 != 0x53))
  {
    return 0;
  }
  return 1;
}

