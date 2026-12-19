#include "m2c_prelude.h"
extern f32 D_0051CD24[];
void advance_effect_timeline_track(void *);
void advance_effect_render_track(void *);
void install_character_transform_resource_context(void *);
void FUN_001f5cb0(void *);
void FUN_002ce7e0(u8 *arg0)
{
  u8 *base;
  u8 *entry;
  s32 group;
  u32 mask;
  u8 *p;
  f32 *x;
  f32 *y;
  f32 new_var2;
  s32 index;
  f32 dt;
  f32 value;
  f32 zero;
  u8 *track;
  entry = *((u8 **) (arg0 + 0x30));
  dt = *D_0051CD24;
  track = *((u8 **) (arg0 + 0x10));
  base = arg0 + 0x30;
  if (entry != 0)
  {
    group = *((s32 *) entry);
    mask = 0;
    do
    {
      index = *((s32 *) (entry + 4));
      if (!((mask >> index) & 1))
      {
        p = base + ((index - 6) * 4);
        x = (f32 *) (p + 0x10);
        *x = (*x) + ((*((f32 *) (entry + 8))) * dt);
        *((f32 *) (p + 0x20)) = (*((f32 *) (p + 0x20))) + ((*((f32 *) (entry + 0xC))) * dt);
        new_var2 = *x;
        value = new_var2;
        y = (f32 *) (p + 0x20);
        if (!(value <= 1.0f))
        {
          zero = 0.0f;
          *((s32 *) x) = 0;
        }
        else
        {
          zero = 0.0f;
          if (value < zero)
          {
            *x = 1.0f;
          }
        }
        value = *y;
        if (!(value <= 1.0f))
        {
          *y = zero;
        }
        else
        {
          if (value < zero)
          {
            *y = 1.0f;
          }
        }
        mask |= 1 << (*((s32 *) (entry + 4)));
        if (mask == 0x3C00)
        {
          break;
        }
      }
      entry += 0x10;
    }
    while ((*((s32 *) entry)) == group);
  }
  if (*((u8 **)(track + 0xC)) != 0)
    advance_effect_timeline_track(track);
  if (*((u8 **)(track + 8)) != 0)
  {
    advance_effect_render_track(track);
    install_character_transform_resource_context(*((void **)*((u8 **)(track + 8))));
  }
  {
    u8 *t = *((u8 **)(arg0 + 0x10));
    u8 *v = *((u8 **)(t + 0x10));
    if (v != 0)
    {
      if (*((f32 *)(*((u8 **)(t + 8)) + 4)) == 0.0f)
        *((f32 *)(v + 4)) = 0.0f;
      FUN_001f5cb0(*((u8 **)(arg0 + 0x10)));
    }
  }
}
