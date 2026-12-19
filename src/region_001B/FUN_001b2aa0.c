#include "m2c_prelude.h"

M2C_UNK reset_character_animation_action_state();

struct CharacterFloatState {
  u8 pad[0x1850];
  f32 value;
};

void FUN_001b2aa0(void *arg0)
{
  s16 temp_v0;
  f32 temp_f0;
  void **new_var;
  *((s16 *) (((s8 *) arg0) + 0xCAE)) = (s16) (*((s16 *) (((s8 *) arg0) + 0xCAC)));
  *((s16 *) (((s8 *) arg0) + 0xCAC)) = 0x2F;
  if ((*((s16 *) (((s8 *) arg0) + 0xCAE))) == (*((s16 *) (((s8 *) arg0) + 0xCAC))))
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = (s16) ((*((s16 *) (((s8 *) arg0) + 0xCB0))) + 1);
  }
  else
  {
    *((s16 *) (((s8 *) arg0) + 0xCB0)) = 0;
  }
  temp_v0 = *((s16 *) (((s8 *) arg0) + 0xCAC));
  switch (temp_v0)
  {
    case 0:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 1U;
      break;

    case 1:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 2U;
      break;

    case 4:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 4U;
      break;

    case 5:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 8U;
      break;

    case 6:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x10U;
      break;

    case 7:

    case 8:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x20U;
      break;

    case 9:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x40U;
      break;

    case 11:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0x80U;
      break;

    default:
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = 0U;
      break;

  }

  if ((*((s8 *) (((s8 *) arg0) + 0x2010))) != 0)
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x8000);
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x2011))) != 0)
  {
    *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x4000);
  }
  *((s32 *) (((s8 *) arg0) + 0xB70)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0xB78))) + 1);
  reset_character_animation_action_state(arg0);
  *((s32 *) (((s8 *) arg0) + 0xCA4)) = 0x3F000000;
  *((s32 *) (((s8 *) arg0) + 0xCA8)) = 0x3E4CCCCD;
  *((s32 *) (((s8 *) arg0) + 0xCB8)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x2003)) = 1;
  *((s8 *) (((s8 *) arg0) + 0x1FFD)) = 1;
  *((s16 *) (((s8 *) arg0) + 0x181C)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x2014)) = 1;
  temp_f0 = *((f32 *) (((s8 *) arg0) + 0x1850));
  if (!(temp_f0 < 25.0f))
  {
    ((struct CharacterFloatState *) arg0)->value = temp_f0 - 25.0f;
    *((s8 *) (((s8 *) arg0) + 0x2014)) = *((s8 *) (((s8 *) arg0) + 0x2014)) + (s8) (s32) ((f32) (*((s16 *) (((s8 *) arg0) + 0xCB4))) * (*((f32 *) (((s8 *) (*(new_var = &arg0))) + 0x1850)) / 25.0f));
  }
  *((s16 *) (((s8 *) arg0) + 0xCB4)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x1A5C)) = 0;
}


