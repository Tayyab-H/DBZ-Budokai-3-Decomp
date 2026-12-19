#include "m2c_prelude.h"

s32 apply_character_animation_distance_delta(u8 *, float, s32);
extern u8 *D_00470570;

s32 try_begin_character_motion_response(u8 *arg0, s32 arg1, u16 arg2)
{
  s16 temp_v1_2;
  s32 temp_v1;
  s32 var_v0;
  s32 var_v1;
  if (D_00470570 != ((void *) 0))
  {
    var_v0 = (*((s32 *) (((s8 *) D_00470570) + 0x8AA8))) & 8;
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
  if ((*((s8 *) (((s8 *) arg0) + 0x2013))) != 0)
  {
    return 0;
  }
  if ((arg2 & 0xFFFF) & 0x80)
  {
    return 0;
  }
  temp_v1 = *((s32 *) (((s8 *) arg0) + 0xB9C));
  if ((u32)(temp_v1 - 0xE) <= 1 || temp_v1 == 0x11)
    var_v1 = 1;
  else
    var_v1 = 0;
  if (var_v1 == 1)
  {
    if (arg1 == 0)
    {
      return 0;
    }
    temp_v1_2 = *((s16 *) (((s8 *) arg0) + 0xCAC));
    if (temp_v1_2 == 0x10)
    {
      return 0;
    }
    if ((*((s16 *) (((s8 *) arg0) + 0xAE4))) & 0x40)
    {
      return 0;
    }
    if (temp_v1_2 == 0x14)
    {
      return 0;
    }
    if (temp_v1_2 == 0x15)
    {
      return 0;
    }
    goto block_31;
  }
  block_31:
  return apply_character_animation_distance_delta(arg0, 3000.0f, 10) != 0;

}


