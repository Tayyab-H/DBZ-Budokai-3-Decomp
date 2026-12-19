#include "m2c_prelude.h"

void process_masked_effect_track_set(s32 arg0, s32 arg1, float arg2);
M2C_UNK store_effect_template_block_index();

void FUN_001f5ab0(void *arg0)
{
  s32 new_var;
  void *temp_a0;
  temp_a0 = *((void **) (((s8 *) arg0) + (0x10 & 0xFFFFu)));
  if ((*((s32 *) (((s8 *) temp_a0) + 0))) != 0)
  {
    store_effect_template_block_index(*((s16 *) (((s8 *) temp_a0) + 0xE)));
    temp_a0 = *((void **) (((s8 *) arg0) + 0x10));
    process_masked_effect_track_set(new_var = *((s32 *) (((s8 *) temp_a0) + 0)), 0, *((float *) (((s8 *) temp_a0) + 4)));
    store_effect_template_block_index(0);
  }
}



