#include "m2c_prelude.h"
s32 advance_pseudorandom_state(s32);
s32 is_phase_in_window_centered_at_180(s32, f32);
s32 lookup_animation_hyper_mode_mask(s32);
f32 measure_maximum_context_planar_distance(s32);
extern s8 D_0044FAB0[];
extern u8 D_0058BBB0[];
s32 update_character_resource_action_mode(u8 *arg0)
{
  s32 context;
  u8 *other;
  u8 *entry;
  u8 *table;
  s16 *thresholds;
  s32 distance;
  s32 band;
  s32 opponent;
  s32 index;
  u8 *weights;
  u32 weight;
  s32 result;
  other = *((u8 **) (arg0 + 0x1354));
  context = *((s32 *) (arg0 + 0x1350));
  entry = D_0058BBB0 + (context * 0xC0);
  table = *((u8 **) (entry + 8));
  thresholds = *((s16 **) (entry + 0xC));
  if (lookup_animation_hyper_mode_mask(context) & 0x80)
  {
    return 0;
  }
  distance = measure_maximum_context_planar_distance(0);
  if (distance < thresholds[0])
  {
    band = 0;
  }
  else
  {
    if (((f32) distance) < (1.2f * ((f32) thresholds[1])))
    {
      band = 1;
    }
    else
    {
      band = 2;
    }
  }
  if ((*((s16 *) (entry + 0x1C))) == 7)
  {
    if (!(((*((f32 *) (arg0 + 0xCB8))) - (*((f32 *) (arg0 + 0x1848)))) < 10.0f))
    {
      opponent = *((s16 *) (other + 0xCAC));
      if ((opponent == 15) || ((opponent >= 6) && (opponent < 9)))
      {
        if (((((u32) advance_pseudorandom_state(0x20)) / 10U) % 100U) < table[0x10E])
        {
          *((s16 *) (entry + 0x1C)) = 5;
          return 0;
        }
      }
    }
    return 1;
  }
  index = *((s16 *) (arg0 + 0xCAC));
  weights = table + (band * 9);
  ;
  index = D_0044FAB0[index];
  weight = *((u16 *) ((table + (index * 18)) + 0x2A));
  if ((*((s16 *) (other + 0xCAC))) == 15)
  {
    weight = (weight * (*((u16 *) (table + 0x112)))) >> 8;
  }
  if ((*((s16 *) (other + 0xCAC))) == 1)
  {
    weight = (weight * (*((u16 *) (table + 0x116)))) >> 8;
  }
  if ((*((s16 *) (other + 0xCAC))) == 16)
  {
    weight = (weight * (*((u16 *) (table + 0x118)))) >> 8;
  }
  if (is_phase_in_window_centered_at_180(*((s32 *) (other + 0x17AC)), 180.0f))
  {
    weight = 0;
  }
  weight = (weights[7] * weight) >> 8;
  result = ((((u32) advance_pseudorandom_state(0x20)) / 10U) % 100U) < weight;
  if (result)
  {
    *((s16 *) (entry + 0x1C)) = 7;
  }
  return result;
}

