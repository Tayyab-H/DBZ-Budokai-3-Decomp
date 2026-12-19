#include "m2c_prelude.h"
s32 advance_pseudorandom_state();
s32 lookup_animation_hyper_mode_mask();
s32 select_character_script_input_mask();
extern void *D_00470570;
typedef struct Character { u8 pad[0x1350]; s32 owner; struct Character *other; } Character;

s32 query_character_script_input_mask_with_mode_override(Character *arg0, s32 arg1)
{
  struct 
  {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
  } params;
  void *temp_s0;
  s32 mode;
  s32 index;
  s32 mask;
  temp_s0 = D_00470570;
  if (((*((s16 *) (((u8 *) temp_s0) + 0x8944))) == 0) || ((*((s16 *) (((u8 *) arg0) + 0x1AD0))) == 0))
  {
    return 0;
  }
  mode = *((s16 *) (((u8 *) temp_s0) + 0x7E2));
  switch (mode)
  {
    case 3:
      if ((*((s8 *) (((u8 *) temp_s0) + 0x8977))) != 3)
    {
      return 0;
    }
      break;

    case 4:
      if (lookup_animation_hyper_mode_mask(mode) & 0x800)
    {
      if (*((s16 *) (((u8 *) arg0->other) + 0x1ACE)))
      {
        index = advance_pseudorandom_state(0x20) & 3;
        mask = 1 << index;
        mode = *((s16 *) (((u8 *) arg0->other) + 0x1ACE));
        while (mode == mask)
        {
          index = (index + 1) % 4;
          mask = 1 << index;
        }

        return mask;
      }
      return 0;
    }
      break;

  }

  params.b = *((s16 *) (((u8 *) arg0) + 0x1AD2));
  params.c = *((s16 *) (((u8 *) arg0->other) + 0x1ACE));
  mode = *((s16 *) (((u8 *) temp_s0) + 0x894A));
  params.a = arg0->owner == mode;
  params.d = (s16) arg1;
  return ((s16) arg1) & select_character_script_input_mask(arg0, &params);
}

