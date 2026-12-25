#include "m2c_prelude.h"
u32 advance_pseudorandom_state(s32);
s32 is_phase_in_window_centered_at_180(s32, float);
s32 passes_character_render_state_gate(void *);
extern u8 D_0058BBB0[];
#define F(p,t,o) (*(t *)((u8 *)(p)+(o)))
s32 roll_character_animation_mode_gate(u8 *arg0, s32 arg1)
{
  u8 *other_entry;
  s32 *flags;
  u32 result;
  s32 base;
  u8 *other;
  s8 *level_field;
  s32 level;
  u8 *entry;
  u8 *action;
  u8 *temp;
  u8 *table;
  s32 index;
  u8 *state;
  s32 scale;
  s32 boost;
  s32 shift;
  s32 chance;
  state = 0;
  action = 0;
  other = *((u8 **) (((u8 *) arg0) + 0x1354));
  table = D_0058BBB0;
  scale = 256;
  entry = table + ((*((s32 *) (((u8 *) arg0) + 0x1350))) * 192);
  level_field = (s8 *)(entry + 0xB5);
  flags = 0;
  result = 0;
  index = *((s32 *) (((u8 *) other) + 0x1350));
  other_entry = table + (index * 192);
  base = *((u16 *) (((u8 *) (*((u8 **) (((u8 *) entry) + 8)))) + 0x12A));
  level = *level_field;
  chance = !passes_character_render_state_gate(arg0) || (*((s16 *)(entry + 0x1C)) != 1);


  boost = 0;
  if (!((*((float *) (((u8 *) entry) + 0xAC))) < 0.0f))
  {
    *((float *)(entry + 0xAC)) = -1.0f;
    return 1;
  }
  temp = *((u8 **) (((u8 *) other) + 0x17A0));
  if (temp)
  {
    action = temp;
    flags = (s32 *) (action + 0x20);
    state = other + 0x1360;
    if ((*((s32 *)(action + 0x20)) & 0x200) != 0)
    {
      boost = 1;
    }
    if ((*((s32 *)(action + 0x20)) & 0x100) != 0U)
    {
      chance = 1;
    }
  }
  if ((*((s8 *) (((u8 *) entry) + 0xA4))) <= (*((s8 *) (((u8 *) other_entry) + 0xA4))))
  {
    scale >>= 1;
  }
  if (is_phase_in_window_centered_at_180(*((s32 *) (((u8 *) arg0) + 0x17AC)), 180.0f))
  {
    scale <<= 1;
  }
  switch (arg1)
  {
    case 1:
      if ((*((s16 *) (((u8 *) entry) + 0x1C))) == 1)
    {
      base = 0;
    }
      boost = 1;
      break;

    case 2:
      shift = (1000 - ((s32) (*((float *) (((u8 *) arg0) + 0x17C0))))) / 333;
      shift = (shift > 0) ? (shift) : (0);
      chance = 1;
      scale <<= shift;
      boost = 1;
      break;

    case 0:
      if (action)
    {
      if ((*flags) & 0x40)
      {
        if ((*((s16 *) (((u8 *) arg0) + 0xCAC))) == 16)
        {
          scale <<= 2;
        }
        else
        {
          scale = (scale * 3) >> 1;
        }
      }
      else
      {
        if ((*((s32 *) (((u8 *) state) + 0x1EC))) == (*((s32 *) (((u8 *) (*((u8 **) (((u8 *) state) + 0x1E4)))) + 8))))
        {
          if ((*((s16 *) (((u8 *) action) + 0xE))) > 0)
          {
            base = 0;
          }
          else
          {
            scale >>= 1;
          }
        }
        else
        {
          if ((*((s16 *) (((u8 *) action) + 0xE))) <= 0)
          {
            scale >>= 1;
          }
          else
          {
            scale >>= 2;
          }
        }
      }
      if (((*((s16 *) (((u8 *) arg0) + 0xCAC))) == 16) && ((*((s16 *) (((u8 *) arg0) + 0xCAE))) >= 2))
      {
        scale <<= 3;
      }
    }
    else
    {
      if (*((s8 *) (((u8 *) other) + 0x2019)))
      {
        scale <<= 2;
      }
    }
      break;

  }

  if (((*((s16 *) (((u8 *) entry) + 0x1C))) == 1) && (!chance))
  {
    scale >>= 4;
  }
  if (chance)
  {
    scale <<= level + 1;
  }
  if (boost)
  {
    scale <<= (level * 2) + 1;
  }
  if ((*((s16 *) (((u8 *) entry) + 0xBE))) > 0)
  {
    scale >>= 2;
  }
  chance = (((base * scale) >> 8) * 100) >> 8;
  if (((((u32) advance_pseudorandom_state(32)) / 10) % 100) < (u32)chance)
  {
    *((s8 *) (((u8 *) entry) + 0xAB)) = arg1;
    result = 1;
  }
  return result;
}



