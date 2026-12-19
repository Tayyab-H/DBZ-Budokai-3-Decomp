#include "m2c_prelude.h"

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

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34], gap at: 0x8. */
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
  if (!(*(f32 *) (character + 0xC58) < 15.0f))
  {
    *(s8 *) (character + 0x1FFD) = (s8) 0;
  }
}

void FUN_001b7620(u8 *arg0)
{
  union { f32 elements[4]; u128 requiredVuAlignment; } sp40;
  f32 temp_f1;
  f32 motionResponse;
  f32 temp_f20;
  s8 *new_var2;
  s8 *new_var6;
  f32 temp_f2;
  s8 *new_var8;
  s32 callbackIndex;
  s8 *new_var4;
  s32 var_v1;
  u8 *temp_v1;
  s16 new_var12;
  motionResponse = 0.0f;
  temp_f20 = *(f32 *) (D_00470570 + 0x88F0) * *(f32 *) (arg0 + 0xC9C);
  temp_f1 = 1.0f - (*(f32 *) (arg0 + 0xCB8) / *(f32 *) (arg0 + 0x180C));
  if (!(motionResponse <= temp_f1))
  {
    motionResponse = 0.0f;
  }
  else
  {
    motionResponse = temp_f1;
  }
  if (!(motionResponse <= 0.0f))
  {
    motionResponse = sinf_0011f4c0(1.5707964f * motionResponse);
    motionResponse *= motionResponse;
  }
  scale_vector4(motionResponse * temp_f20, sp40.elements, (const f32 *) (arg0 + 0xD0));
  new_var2 = (s8 *) arg0;
  temp_v1 = arg0 + 0x40;
  {
    u8 *vu_ptr0 = (u8 *) (&sp40);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_v1)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_v1)
}
  }
  advance_character_frame_state_with_unit_scale(arg0, 0);
  new_var12 = *((s16 *) (arg0 + 0xCB4));
  switch (new_var12)
  {
    case 1:
      *(f32 *) (arg0 + 0xC58) = (f32) (*(s32 *) (arg0 + 0xC5C)) *
        (*(f32 *) (arg0 + 0xCB8) / *(f32 *) (arg0 + 0x180C));
      break;
    default:
      if (*(f32 *) (arg0 + 0xCB8) < 10.0f)
      {
        *(f32 *) (arg0 + 0xC58) = 10.0f * sinf_0011f4c0(1.5707964f *
          (*(f32 *) (arg0 + 0xCB8) / 10.0f));
      }
      break;
  }
  new_var8 = (s8 *) arg0;
  temp_f2 = ((f32) (*((s32 *) (new_var8 + 0xC5C)))) - (*((f32 *) (new_var8 + 0xC58)));
  new_var6 = new_var8;
  *((f32 *) (new_var8 + 0xC60)) = temp_f2;
  if (!(temp_f2 <= 15.0f))
  {
    f32 otherRemaining = *(f32 *) (*(u8 **) (arg0 + 0x1354) + 0xC60);
    if ((otherRemaining < temp_f2) && (otherRemaining <= 8.0f))
    {
      goto block_17;
    }
  }
  else
  {
    block_17:
    update_render_transition_flags(arg0, 0);
  }
  if (((*((s32 *) (new_var6 + 0xC64))) != 0) || (!((*((f32 *) (new_var8 + 0xCB8))) < (*((f32 *) (new_var2 + 0x1804))))))
  {
    var_v1 = 1;
    new_var4 = new_var8;
    *((s32 *) (new_var4 + 0x1864)) = 1;
    if ((*((s8 *) (new_var4 + 0x1FF9))) != 0)
    {
      var_v1 = (((*(f32 *) (arg0 + 0x44) -
              *(f32 *) (*(u8 **) (arg0 + 0xBB4) + 0xC)) -
              *(f32 *) (arg0 + 0x1844)) <= 0.0f) ? 1 : 0;
      if (var_v1 != 0)
      {
        *(s8 *) (arg0 + 0x1FF9) = 0;
        *(s32 *) (arg0 + 0x1864) |= 8;
        *(s32 *) (arg0 + 0xCA4) = 0;
        *(s32 *) (arg0 + 0xCA8) = 0x3DCCCCCD;
      }
    }
    if (*(s16 *) (arg0 + 0x13A4) > -1)
    {
      callbackIndex = select_character_render_action_callback(arg0);
    }
    else
    {
      callbackIndex = select_character_render_callback_from_animation_state(arg0);
    }
    set_character_animation_transform(arg0);
    if (!callbackIndex)
    {
      *((s16 *) (((s8 *) arg0) + 0xCB4)) = 1;
    }
    else
    {
      *((s16 *) (new_var6 + 0xCB4)) = 0;
    }
    *((s8 *) (new_var4 + 0x2004)) = 1;
    *((s8 *) (new_var4 + 0x1FFB)) = 1;
    if (callbackIndex != 0xF)
    {
      *((s16 *) (new_var4 + 0xCB6)) = 0;
    }
    *((s8 *) (new_var4 + 0x2006)) = 0;
    D_00468460[callbackIndex](arg0);
    record_character_animation_status_event(1, arg0);
    *((s32 *) (new_var4 + 0x1808)) = 0x41F00000;
  }
}
