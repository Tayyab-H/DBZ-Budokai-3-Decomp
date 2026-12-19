#include "m2c_prelude.h"

s16 query_character_script_input_mask(void *, s32);
s32 query_character_script_input_range(void *);
extern u8 *D_00470570;

s32 process_character_script_input_callback_05(u8 **arg0)
{
  u8 *p;
  u8 *g;
  s32 v;
  f32 r;
  f32 t;
  s32 i;
  s32 best;
  s32 base;

  p = *arg0;
  g = D_00470570;
  if (*(s16 *)(p + 0x13A4) > -1)
  {
    v = query_character_script_input_mask(p + 0x1360, 0xF);
  }
  else
  {
    v = query_character_script_input_range(p);
  }
  *(s16 *)(p + 0x1ACE) = 0;
  if (*(s16 *)(p + 0x1AD6) != 0)
  {
    return 0;
  }
  r = *(f32 *)(p + 0x17E4) / *(f32 *)(p + 0x17E8);
  if (*(u8 **)(g + 0x8934) == p)
  {
    r *= 0.5f;
  }
  t = *(f32 *)(p + 0x1AD8) + *(f32 *)(g + 0x88F0) * (2.5f * (1.0f + r));
  *(f32 *)(p + 0x1AD8) = t;
  if (t > 100.0f)
  {
    *(f32 *)(p + 0x1AD8) = t - 100.0f;
  }
  if (v != 0)
  {
    best = 1;
    i = 0;
    base = (s32)*(f32 *)(p + 0x1AD8);
    base -= 2;
    do
    {
      s32 m = (base + i + 101) % 101;
      if (best < m)
      {
        best = m;
      }
      i++;
    } while (i < 4);
    *(s16 *)(p + 0x1ACE) = best;
    *(f32 *)(p + 0x1ADC) = *(f32 *)(p + 0x1ADC) + (f32)best;
    *(f32 *)(p + 0x1AD8) = 0.0f;
    return 1;
  }
  return 0;
}
