#include "m2c_prelude.h"

void update_mapped_short_track_values(u32 arg0, u32 arg1, f32 arg2);

void FUN_001f5b90(void *arg0)
{
  u32 new_var3;
  int new_var;
  int new_var2;
  void *temp_a1;
  temp_a1 = *((void **) (((s8 *) arg0) + 0xC));
  new_var = 0x10;
  if (temp_a1 != ((void *) 0))
  {
    *((s32 *) (((s8 *) temp_a1) + 0x18)) = 1;
    new_var2 = ((*((s32 *) (((s8 *) temp_a1) + 8))) + 1) << new_var;
    new_var3 = *((s32 *) (((s8 *) temp_a1) + 0x10));
    new_var2 = new_var2 | new_var3;
    update_mapped_short_track_values(*((s32 *) (((s8 *) temp_a1) + 0)), new_var2, *((f32 *) (((s8 *) temp_a1) + 4)));
  }
}


