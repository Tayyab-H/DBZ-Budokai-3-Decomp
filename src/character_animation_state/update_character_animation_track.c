#include "m2c_prelude.h"
void apply_motion_track_sample_to_object(void *, f32);
void update_motion_track_sample_history(void *, s32, s32);
void update_short_time_track_sample_state(void *);

static inline s32 check(u8 *m, s32 sel)
{
 u8 *p;
 s32 j = sel & 0xffff;
 s32 i = (sel >> 16) - 1;
 if (i < 0) return 0;
 if (i >= 16) return 0;
 p = ((u8 **)(m + 0x2c))[i];
 if (!p) return 0;
 if (j >= 0 && j < *(s32 *)(p + 0x14)) {
   p = *(u8 **)(p + 0x18);
   if (*(s32 *)((j << 4) + (u32)p + 4) > 0) return 1;
 }
 return 0;
}
void update_character_animation_track(u8 *o)
{
  u8 *m;
  s32 sel;
  f32 time;
  if ((*((s8 *) (o + 0x66c))) != 0)
  {
    return;
  }
  m = *((u8 **) (o + 0x540));
  if (!m)
  {
    return;
  }
  sel = *((s32 *) (o + 0x640));
  if (((*((s32 *) (o + 0x640))) >= 0) && check(m, sel))
  {
    if ((*((s32 *) (m + 0x78))) != sel)
    {
      *((s8 *) (m + 0x6e)) = -1;
      *((s8 *) (m + 0x6c)) = -1;
      *((s32 *) (m + 0x70)) = -1;
      *((f32 *) (m + 0x74)) = -1.0f;
      *((s8 *) (m + 0x6d)) = -1;
      *((s8 *) (m + 0x6f)) = -1;
      *((s32 *) (m + 0x78)) = sel;
    }
    time = *((f32 *) (o + 0x644));
    if (!(time <= (*((f32 *) (m + 0x74)))))
    {
      *((s32 *) (m + 0x70)) = -1;
    }
    *((f32 *) (m + 0x7c)) = time;
    update_short_time_track_sample_state(m + 0x20);
  }
  else
  {
    update_motion_track_sample_history(m, 0, 0);
  }
  if ((*((s8 *) (m + 0x6c))) == (*((s8 *) (m + 0x6d))))
  {
    time = 0.6f;
  }
  else
  {
    time = 0.75f;
  }
  apply_motion_track_sample_to_object(m + 0x20, time);
}

