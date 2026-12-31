#include "m2c_prelude.h"

void FUN_001d7cc0(u8 *, s32);

s32 apply_character_animation_value_delta(u8 *arg0, s32 arg1, f32 fparg0)
{
  f32 value;
  f32 selected;
  if (fparg0 < 0.0f)
  {
    if ((*((s8 *) (arg0 + 0x1FF8))) != (-1))
    {
      value = (*((f32 *) (arg0 + 0x17E4))) + fparg0;
      *((f32 *) (arg0 + 0x17E4)) = value;
      if (value > 1000.0f) value = 1000.0f;
      else value = value < 0.0f ? 0.0f : value;
      *((f32 *) (arg0 + 0x17E4)) = value;
      if (value <= 300.0f)
      {
        *((s32 *) (arg0 + 0x17EC)) = 0;
      }
      else
      {
        if (value <= 600.0f)
        {
          *((s32 *) (arg0 + 0x17EC)) = 1;
        }
        else
        {
          *((s32 *) (arg0 + 0x17EC)) = 2;
        }
      }
    }
    return 0;
  }
  value = (*((f32 *) (arg0 + 0x17E4))) + fparg0;
  *((f32 *) (arg0 + 0x17E4)) = value;
  if (value > 1000.0f) value = 1000.0f;
  else value = value < 0.0f ? 0.0f : value;
  *((f32 *) (arg0 + 0x17E4)) = value;
  if (value <= 300.0f)
  {
    *((s32 *) (arg0 + 0x17EC)) = 0;
  }
  else
  {
    if (value <= 600.0f)
    {
      *((s32 *) (arg0 + 0x17EC)) = 1;
    }
    else
    {
      *((s32 *) (arg0 + 0x17EC)) = 2;
    }
  }
  if ((((arg1 & 1) && ((*((s8 *) (arg0 + 0x2010))) == 0)) && ((*((s8 *) (arg0 + 0x2013))) == 0)) && (!((*((f32 *) (arg0 + 0x17E4))) <= 800.0f)))
  {
    if ((*((f32 *) (arg0 + 0x1A40))) > 0.0f)
    {
      selected = *((f32 *) (arg0 + 0x17D4));
    }
    else
    {
      selected = *((f32 *) (arg0 + 0x17D0));
    }
    if (selected < 1000.0f)
    {
      FUN_001d7cc0(arg0, 1);
    }
  }
  return 0;
}

