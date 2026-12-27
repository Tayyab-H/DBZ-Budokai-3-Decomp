#include "m2c_prelude.h"

void FUN_001abd30(void *);
void FUN_001dd680(void *, s32);
void advance_character_frame_state_with_unit_scale(void *character_state, s32 preserve_terminal_state);
void record_character_animation_status_event(s32 selector, void *character_state);
void scale_vector4(f32 scale, f32 destination[4], const f32 source[4]);
s32 select_character_render_action_callback(void *character_state);
s32 select_character_render_callback_from_animation_state(void *character_state);
void set_character_animation_transform(void *character_state);
f32 sinf_0011f4c0(f32);
typedef void (*CharacterRenderActionCallback)(void *character_state);
extern CharacterRenderActionCallback const D_00468460[52];
extern u8 *D_00470570;

static inline void update_render_transition_flags(u8 *character, s32 event)
{
  if (event == -1)
  {
    event = *(s16 *) (character + 0xCAC);
  }
  switch (event)
  {
    case 0: *(u16 *) (character + 0xCB2) = 1; break;
    case 1: *(u16 *) (character + 0xCB2) = 2; break;
    case 4: *(u16 *) (character + 0xCB2) = 4; break;
    case 5: *(u16 *) (character + 0xCB2) = 8; break;
    case 6: *(u16 *) (character + 0xCB2) = 0x10; break;
    case 7:
    case 8: *(u16 *) (character + 0xCB2) = 0x20; break;
    case 9: *(u16 *) (character + 0xCB2) = 0x40; break;
    case 11: *(u16 *) (character + 0xCB2) = 0x80; break;
    default: *(u16 *) (character + 0xCB2) = 0; break;
  }
  if (*(s8 *) (character + 0x2010) != 0)
  {
    *(u16 *) (character + 0xCB2) |= 0x8000;
  }
  if (*(s8 *) (character + 0x2011) != 0)
  {
    *(u16 *) (character + 0xCB2) |= 0x4000;
  }
}

void FUN_001b7cf0(u8 *arg0)
{
  union { f32 elements[4]; u128 requiredVuAlignment; } sp40;
  f32 response;
  s8 *actor_bytes;
  f32 elapsed;
  f32 scale;
  f32 motion_response;
  s32 motion_flags;
  s32 callback_index;
  s32 within_height;
  u8 *position;
  actor_bytes = (s8 *) arg0;
  motion_response = 0.0f;
  scale = *(f32 *)(D_00470570 + 0x88F0) * *(f32 *)(arg0 + 0xC9C);
  response = 1.0f - ((*((f32 *) (actor_bytes + 0xCB8))) / (*((f32 *) (actor_bytes + 0x180C))));
  if (!(motion_response <= response))
  {
    motion_response = 0.0f;
  }
  else
  {
    motion_response = response;
  }
  if (!(motion_response <= 0.0f))
  {
    motion_response = sinf_0011f4c0(1.5707964f * motion_response);
    motion_response = motion_response * motion_response;
  }
  scale_vector4(motion_response * scale, sp40.elements, (const f32 *)(arg0 + 0xD0));
  position = arg0 + 0x40;
  {
    u8 *vu_ptr0 = (u8 *) (&sp40);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(position)
}
  }
  advance_character_frame_state_with_unit_scale(arg0, 0);
  elapsed = *((f32 *) (actor_bytes + 0xCB8));
  if (elapsed < 10.0f)
  {
    *((f32 *) (actor_bytes + 0xC58)) = (f32) (10.0f * sinf_0011f4c0(1.5707964f * (elapsed / 10.0f)));
    *((f32 *) (actor_bytes + 0xC60)) = (f32) (((f32) (*((s32 *) (actor_bytes + 0xC5C)))) - (*((f32 *) (actor_bytes + 0xC58))));
  }
  if (*(f32 *)(actor_bytes + 0xC60) <= 15.0f)
  {
    update_render_transition_flags(arg0, 0);
  }
  if (((*((s32 *) (actor_bytes + 0xC64))) != 0) || (!((*((f32 *) (actor_bytes + 0xCB8))) < (*((f32 *) (actor_bytes + 0x1804))))))
  {
    motion_flags = *((s32 *) (((s8 *) (*((u8 **) (actor_bytes + 0xB74)))) + 0x10));
    *((s32 *) (actor_bytes + 0x1864)) = 1;
    if ((!(motion_flags & 3)) && ((*((s8 *) (actor_bytes + 0x1FF9))) != 0))
    {
      within_height = (((*(f32 *)(arg0 + 0x44) -
               *(f32 *)(*(u8 **)(arg0 + 0xBB4) + 0xC)) -
               *(f32 *)(arg0 + 0x1844)) <= 0.0f) ? 1 : 0;
      if (within_height != 0)
      {
        *((s8 *) (actor_bytes + 0x1FF9)) = 0;
        *((s32 *) (actor_bytes + 0x1864)) = (s32) ((*((s32 *) (actor_bytes + 0x1864))) | 8);
      }
    }
    set_character_animation_transform(arg0);
    *((s16 *) (actor_bytes + 0xCB4)) = 0;
    FUN_001dd680(arg0, 0);
    if (motion_flags & 1)
    {
      *((s16 *) (actor_bytes + 0xCB4)) = 0;
      callback_index = 0x12;
      FUN_001abd30(arg0 + 0x1360);
    }
    else
    {
      if (motion_flags & 2)
      {
        *((s16 *) (actor_bytes + 0xCB4)) = 1;
        callback_index = 0x12;
        FUN_001abd30(arg0 + 0x1360);
      }
      else
      {
        if (*(s16 *)(actor_bytes + 0x13A4) > -1)
        {
          callback_index = select_character_render_action_callback(arg0);
        }
        else
        {
          callback_index = select_character_render_callback_from_animation_state(arg0);
        }
        if (callback_index == 0)
        {
          *((s16 *) (actor_bytes + 0xCB4)) = 1;
        }
        else
        {
          *((s16 *) (actor_bytes + 0xCB4)) = 0;
        }
      }
    }
    *((s8 *) (actor_bytes + 0x2004)) = 1;
    *((s8 *) (actor_bytes + 0x1FFB)) = 1;
    if (callback_index != 0xF)
    {
      *((s16 *) (actor_bytes + 0xCB6)) = 0;
    }
    *((s8 *) (actor_bytes + 0x2006)) = 0;
    D_00468460[callback_index](arg0);
    record_character_animation_status_event(1, arg0);
  }
}








