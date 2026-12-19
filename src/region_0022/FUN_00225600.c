#include "m2c_prelude.h"

void FUN_00259d90(s32 a, s32 b);
void FUN_00259eb0(s32 a, float f);
s32 find_character_animation_scale_key_index();

void FUN_00225600(void *arg0)
{
  s32 temp_a0;
  s32 temp_v0;

  temp_a0 = *((s32 *) (((s8 *) arg0) + 0));
  if (temp_a0 == -1) {
    if ((*((s32 *) (((s8 *) arg0) + 4))) == 0) {
      FUN_00259d90(0, 2);
      FUN_00259d90(1, 2);
    } else {
      FUN_00259eb0(0, 1.0f);
      FUN_00259eb0(1, 1.0f);
    }
  } else {
    temp_v0 = find_character_animation_scale_key_index(temp_a0);
    if ((*((s32 *) (((s8 *) arg0) + 4))) == 0) {
      FUN_00259d90(temp_v0, 2);
    } else {
      FUN_00259eb0(temp_v0, 1.0f);
    }
  }
}
