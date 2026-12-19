#include "m2c_prelude.h"

M2C_UNK advance_render_animation_node();

void FUN_0022bff0(void *arg0)
{
  s32 temp_a0;
  s32 temp_a1;
  s8 *new_var;
  advance_render_animation_node(*((void **) (((s8 *) arg0) + 0x18)));
  temp_a1 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + ((unsigned long) 0x18))))) + 8));
  if (temp_a1 == 0xFF)
  {
    *((s32 *) (((s8 *) arg0) + 0xC)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0xC))) | 0x100);
    return;
    *((s32 *) ((new_var = (s8 *) arg0) + 0xC)) = (s32) (temp_a0 | 0x100);
  }
  temp_a0 = *((s64 *) (((s8 *) arg0) + 0xC));
  if (temp_a0 & temp_a1)
  {
    *((s32 *) ((new_var = (s8 *) arg0) + 0xC)) = (s32) (temp_a0 | 0x100);
  }
}


