#include "m2c_prelude.h"

void FUN_001d7cc0(u8 *, s32);
s32 apply_character_animation_distance_delta(u8 *, s32, f32);
s32 apply_character_animation_value_delta(f32, void *, u32);
s32 count_character_animation_selector_matches(void *, s32);
extern u8 *D_00470570;
extern u8 D_004E0660[];

static inline f32 active_distance(const u8 *state)
{
  f32 phase = *(const f32 *) (state + 0x1A40);
  f32 result;
  if (phase > 0.0f)
    result = *(const f32 *) (state + 0x17D4);
  else
    result = *(const f32 *) (state + 0x17D0);
  return result;
}

static inline f32 nonnegative_step(f32 step)
{
  if (step > 0.0f)
    return step;
  return 0.0f;
}

void FUN_001d5c40(u8 *arg0)
{
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f3;
  f32 var_f12;
  f32 var_f1_2;
  f32 var_f20;
  f32 var_f22;
  f32 var_f21;
  f32 var_f4;
  s16 temp_a1;
  s32 var_t0;
  s32 var_t1;
  u8 *var_t0_2;
  s32 temp_a3;
  s32 temp_a2;
  s8 temp_a0;
  u8 var_v1_2;
  u8 *temp_a1_2;
  u8 *temp_a2_2;
  s8 *new_var6 = (s8 *) arg0;
  u8 *context = D_00470570;
  u8 *var_a3;
  f32 var_f3;
  u8 *var_v1;
  temp_a2 = *((s16 *) (((s8 *) arg0) + 0x1FF0));
  temp_a1 = temp_a2;
  var_f20 = 0.0f;
  if (temp_a1 == 0)
  {
    var_v1 = (void *) 0;
  }
  else
  {
    var_v1 = (&(*D_004E0660)) + (temp_a1 * 0x28);
  }
  if (var_v1 != ((void *) 0))
  {
    var_v1_2 = *((u8 *) (((s8 *) var_v1) + 0x15));
  }
  else
  {
    var_v1_2 = 0;
  }
  if ((var_v1_2 & 0xFF) == 0x70)
  {
    apply_character_animation_distance_delta(arg0, 0x10, -(*(f32 *) (arg0 + 0x17D4)));
    return;
  }
  if (*(s16 *) (arg0 + 0xCAC) == 0x32)
  return;
  temp_a0 = *(s8 *) (arg0 + 0x2013);
  if (temp_a0 != 0)
  return;
  if ((*((s8 *) (new_var6 + 0x2010))) != 0)
  {
    var_f20 = 100.0f;
    if ((*(s16 *) (*(u8 **) (arg0 + 0xBB0)) != 0) && (count_character_animation_selector_matches(0, 0x1B) > 0))
    {
      var_f20 *= 2.0f;
    }
    var_a3 = *((u8 **) (new_var6 + 0x1CF4));
    temp_a2 = *((s16 *) (((s8 *) var_a3) + 0x34));
    var_t0 = 0;
    if (var_t0 < temp_a2)
    {
      do
      {
        temp_a1_2 = (&(*D_004E0660)) + ((*((s16 *) (((s8 *) var_a3) + 0x36))) * 0x28);
        if ((*((u8 *) (((s8 *) temp_a1_2) + 0x15))) == 0x17)
        {
          var_f20 -= (((f32) (*((s16 *) (((s8 *) temp_a1_2) + 0x16)))) * (100.0f + (*(f32 *) (arg0 + 0x1FB8)))) / 100.0f;
        }
        var_t0 += 1;
        var_a3 += 2;
      }
      while (var_t0 < temp_a2);
    }
    var_f12 = nonnegative_step((5.0f * var_f20) / 100.0f);
    var_f12 *= *(f32 *) (context + 0x88F0);
    apply_character_animation_distance_delta(arg0, 4, var_f12);
    apply_character_animation_value_delta(0.5f, arg0, 0);
    temp_f0 = active_distance(arg0);
    if (!(temp_f0 <= 0.0f))
      return;
    FUN_001d7cc0(arg0, 1);
    return;
  }
  else
  {
    if (temp_a0 != 1)
    {
      var_f21 = active_distance(arg0);
      if ((*(s16 *) (*(u8 **) (arg0 + 0xBB0)) != 0) && (count_character_animation_selector_matches(0, 0x1B) > 0))
      {
        var_f22 = 0.0f;
      }
      else
      {
        typedef struct { s8 target; u8 reserved[19]; } DistanceEntry;
        s32 index = *(s32 *) (arg0 + 0xBA4);
        u8 *table = *(u8 **) (arg0 + 0x1CF8);
        var_f22 = (f32) (((DistanceEntry *) (table + 0xDD))[index].target * 1000);
      }
      if (!((*((f32 *) (((s8 *) arg0) + (0x1854 & 0xFFFFFFFFu)))) <= 0.0f))
      {
        if (var_f21 < (*((f32 *) (((s8 *) arg0) + 0x17D4))))
        {
          *((f32 *) (((s8 *) arg0) + 0x1854)) = 0.0f;
        }
        {
          f32 timer = *(f32 *) (arg0 + 0x1854);
          f32 frame_step = *(f32 *) (context + 0x88F0);
          *(f32 *) (arg0 + 0x1854) = timer - frame_step;
        }
      }
      else
      {
        if (var_f21 < var_f22)
        {
          if (*(s16 *) (D_00470570 + 0x7F8) == 2)
          {
            var_f20 = 0.0f;
          }
          else
          {
            temp_f3 = var_f22 - var_f21;
            temp_f0 = (0.01f * (f32) (*(s16 *) (*(u8 **) (arg0 + 0xBB0) + 0xA))) * (*(f32 *) (context + 0x88F0));
            if (temp_f3 < temp_f0)
              var_f20 -= temp_f3;
            else
              var_f20 -= temp_f0;
          }
        }
        else
        {
          if (!(var_f21 <= var_f22))
          {
            if (((*((s16 *) (((s8 *) (*((u8 **) (new_var6 + 0xBB0)))) + 0))) != 0) && (count_character_animation_selector_matches(0, 0x1B) > 0))
            {
              var_f1_2 = 3.0f;
            }
            else
            {
              var_f1_2 = 0.01f * (f32) (*(s16 *) (*(u8 **) (arg0 + 0xBB0) + 0xC));
            }
            var_f3 = var_f1_2 * (*(f32 *) (context + 0x88F0));
            if ((*((s8 *) (((s8 *) arg0) + 0x1FD3))) > 0)
            {
              var_t0_2 = *((u8 **) (((s8 *) new_var6) + 0x1CF4));
              var_f4 = 100.0f;
              temp_a3 = *(s16 *) (var_t0_2 + 0x34);
              var_t1 = 0;
              if (var_t1 < temp_a3)
              {
                do
                {
                  temp_a2_2 = (&(*D_004E0660)) + ((*((s16 *) (((s8 *) var_t0_2) + 0x36))) * 0x28);
                  if ((*((u8 *) (((s8 *) temp_a2_2) + 0x15))) == 0x16)
                  {
                    var_f4 -= (((f32) (*((s16 *) (((s8 *) temp_a2_2) + 0x16)))) * (100.0f + (*(f32 *) (arg0 + 0x1FB8)))) / 100.0f;
                  }
                  var_t1 += 1;
                  var_t0_2 += 2;
                }
                while (var_t1 < temp_a3);
              }
              var_f3 = nonnegative_step((var_f3 * var_f4) / 100.0f);
            }
            temp_f0_2 = var_f21 - var_f22;
            if (temp_f0_2 < var_f3)
            {
              var_f20 += temp_f0_2;
            }
            else
            {
              var_f20 = var_f20 + var_f3;
            }
          }
        }
      }
      if (var_f20)
        apply_character_animation_distance_delta(arg0, 0, var_f20);
    }
  }
}
