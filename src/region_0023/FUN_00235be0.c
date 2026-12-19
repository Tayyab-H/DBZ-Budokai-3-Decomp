#include "m2c_prelude.h"

s32 advance_pseudorandom_state(s32);
f32 measure_maximum_context_planar_distance(s32, s32);
extern s8 D_0044FAB0[];
extern u8 D_0058BBB0[];

s32 FUN_00235be0(u8 *arg0)
{
  s32 context;
  u8 *other;
  u8 *entry;
  s32 special;
  u8 *table;
  s16 *thresholds;
  s32 distance;
  s32 band;
  u8 *weights;
  s32 opponent;
  s32 index;
  u8 *record;
  u32 weight;
  u32 shift;
  context = *((s32 *) (arg0 + 0x1350));
  other = *((u8 **) (arg0 + 0x1354));
  entry = D_0058BBB0 + (context * 0xC0);
  table = *((u8 **) (entry + 8));
  thresholds = *((s16 **) (entry + 0xC));
  distance = measure_maximum_context_planar_distance(0, context);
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
  index = *((s16 *) (arg0 + 0xCAC));
  weights = table + (band * 9);
  opponent = *((s16 *) (other + 0xCAC));
  special = 0;
  index = D_0044FAB0[index];
  record = (table + (index * 18)) + 0x1C;
  if ((opponent == 9) || ((*((s16 *) (other + 0xCAC))) == 5))
  {
    special = 1;
  }
  weight = *((u16 *) (record + 0xC));
  if (!((*((f32 *) (other + 0x1848))) <= 0.0f))
  {
    weight = (weight * (*((u16 *) (table + 0x10A)))) >> 8;
  }
  if (special)
  {
    weight = (weight * (*((u16 *) (table + 0x10C)))) >> 8;
  }
  shift = (weights[6] * weight) >> 8;
  return (((((u32) advance_pseudorandom_state(0x20)) / 10U) % 100U) << shift) != 0;
}

