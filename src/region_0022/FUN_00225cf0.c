#include "m2c_prelude.h"

void * FUN_0021c620();
void FUN_00259eb0(s32 arg0, float arg1);
s32 find_character_animation_scale_key_index();

void FUN_00225cf0(s32 *arg0)
{
  int new_var;
  void *temp_v0;
  temp_v0 = FUN_0021c620(*arg0);
  *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0))) | 0x2000);
  *((s32 *) (((s8 *) temp_v0) + 0x2C)) = 0;
  FUN_00259eb0(find_character_animation_scale_key_index(*arg0), 1.0f);
}

