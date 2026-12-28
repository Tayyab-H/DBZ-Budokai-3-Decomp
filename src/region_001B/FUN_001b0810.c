#include "m2c_prelude.h"
typedef union {u128 alignment; f32 xyzw[4];} TaskVec;
typedef struct {TaskVec eye,aim;s32 enabled,motion_kind,variant;u32 field2c;s32 selector_flags;u32 clip_file_word;s32 clip_index;f32 start_frame,frame_count,blend;u32 field48;f32 yaw;} TaskMotionRecord;
void FUN_001a8770(s32, TaskMotionRecord *);
void FUN_0021c5d0(s32);
void dispatch_character_light_scene_with_current_vector(s32);
void initialize_character_animation_state(u8 *);
void mask_and_set_render_feature_flags(u32, u32);
void memset_001258f8(void *, s32, s32);
void release_character_render_context_and_components(void *, s32);
void reset_character_audio_route_gains(s32);
extern u8 *D_00470570;
s32 FUN_001b0810(s32 *arg0)
{
  u8 *base;
  u8 *character;
  s32 i;
  u8 *p;
  s32 alive;
  s32 active;
  s32 special;
  s32 count;
  s32 j;
  s16 index;
  TaskMotionRecord buffer;
  base = D_00470570;
  if (!base)
  {
    return 0;
  }
  if ((*((s16 *) (base + 0x8948))) != (*arg0))
  {
    return 0;
  }
  special = 0;
  alive = 0;
  index = *((s16 *) (base + 0x8952));
  if(index!=0) {
    s32 offset=(s16)((s32)index)*0x2020;
    u8 *record=(u8 *)((u32)offset+(u32)base);
    if(*(s8 *)(record+0x808)<=-1) special=1;
  }
  *((s16 *) (base + 0x8944)) = 0;
  active = 0;
  *((s16 *) (base + 0x894C)) = 0;
  *((s16 *) (base + 0x894E)) = 0;
  *((s16 *) (base + 0x8952)) = 0;
  *((s8 *) (base + 0x8AAD)) = 0;
  *((s8 *) (base + 0x8AAE)) = 1;
  *((s8 *) (base + 0x8AAF)) = 1;
  *((s8 *) (base + 0x8AB2)) = 0;
  *((s8 *) (base + 0x8AB3)) = -1;
  *((s32 *) (base + 0x892C)) = 0;
  *((s8 *) (base + 0x8AB8)) = 0;
  count = *((s32 *) (base + 0x88D8));
  i = 0;
  if (0 < count)
  {
    p = base;
    do
    {
      character = p + 0x830;
      if (((*((s8 *) (p + 0x206F))) >= 0) || ((*((s32 *) (character + 0x1AC4))) > 0))
      {
        active = 1;
        break;
      }
      i++;
      p += 0x2020;
    }
    while (i < count);
  }
  j = 0;
  if (0 < count)
  {
    p = base;
    do
    {
      character = p + 0x830;
      if ((*((s8 *) (p + 0x2828))) >= 0)
      {
        if (((!special) && (!(*((s8 *) (base + 0x8AB1))))) && (!active))
        {
          *((s8 *) (character + 0x1FF8)) = 2;
        }
        *((s16 *) (character + 0xCB6)) = 0;
      }
      *((s8 *) (character + 0xCBE)) = 0;
      *((s32 *) (character + 0x1A08)) = 0;
      *((s8 *) (character + 0x1A5E)) = -1;
      *((s8 *) (character + 0x1A64)) = 0;
      *((s8 *) (character + 0x2004)) = 1;
      initialize_character_animation_state(character + 0xCD0);
      if ((*((s32 *) (character + 0x1AC4))) > 0)
      {
        alive = 1;
        *((s8 *) (base + 0x8AAD)) = alive;
      }
      release_character_render_context_and_components(character, -1);
      p += 0x2020;
      j++;
    }
    while (j < (*((s32 *) (base + 0x88D8))));
  }
  reset_character_audio_route_gains(0);
  if (!(*((s8 *) (base + 0x8AB1))))
  {
    if ((!alive) || (!(*((s16 *) (base + 0x8950)))))
    {
      memset_001258f8(&buffer, 0, sizeof(buffer));
      buffer.selector_flags = 2;
      buffer.enabled = 0;
      buffer.motion_kind = 0;
      FUN_001a8770(1, &buffer);
    }
    if (!alive)
    {
      FUN_0021c5d0(3);
    }
  }
  *((s16 *) (base + 0x8950)) = 0;
  dispatch_character_light_scene_with_current_vector(1);
  mask_and_set_render_feature_flags(-5, 0);
  return 0;
}


