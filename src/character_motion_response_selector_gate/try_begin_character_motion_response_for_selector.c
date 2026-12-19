#include "m2c_prelude.h"

s32 apply_character_animation_distance_delta(u8 *arg0, f32 arg1, s32 arg2);
extern u8 *D_00470570;

s32 try_begin_character_motion_response_for_selector(u8 *arg0, void *arg1, s32 arg2, u16 arg3)
{
  s32 var_v0;
  if (D_00470570 != ((void *) 0))
  {
    var_v0 = (*((s32 *) (((s8 *) D_00470570) + 0x8AA8))) & 4;
  }
  else
  {
    var_v0 = 0;
  }
  if (var_v0 != 0)
  {
    return 0;
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x1FF8))) != 2)
  {
    return 0;
  }
  if ((*((s16 *) (((s8 *) arg0) + 0xCAC))) == 0x12)
  {
    return 0;
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x2013))) != 0)
  {
    return 0;
  }
  if ((arg3 & 0xFFFF) & 0x40)
  {
    return 0;
  }
  if ((arg2 != 0) && (arg2 != 5))
  {
    return 0;
  }
  if (apply_character_animation_distance_delta(arg0, 300.0f, 0xA) != 0)
  {
    return 1;
  }
  return 0;
}

