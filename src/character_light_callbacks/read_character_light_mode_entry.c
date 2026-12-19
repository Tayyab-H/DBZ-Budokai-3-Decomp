#include "m2c_prelude.h"

extern s16 D_00447454[];

s16 read_character_light_mode_entry(void *arg0)
{
  s16 var_v0;
  var_v0 = 0;
  if (arg0 != ((void *) 0))
  {
    u8 *base = ((u8 *) D_00447454) + ((((s32 *) arg0)[3] * 3) << 5);
    var_v0 = *(s16 *)(base + (((s32 *) arg0)[4] << 3));
  }
  return var_v0;
}


