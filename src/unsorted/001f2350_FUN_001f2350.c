#include "m2c_prelude.h"

void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 exchange_render_packed_color_word(s32);
u8 *get_current_collision_scene_record(void);
void set_descriptor_context_pointer(void *);
void set_render_alpha_factor(f32);
void set_resource_translation_context(u8 *, s32);
void update_render_state_words(s32, s32, s32, s32, s32);
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 *D_0047064C;
extern union { u128 quad; f32 lanes[4]; } D_0051CCD0;

void FUN_001f2350(u8 *arg0)
{
  u8 *descriptor = arg0 + 0x30;
  u8 *resource = *((u8 **) (arg0 + 0x34));
  if (resource != 0)
  {
    D_00470238 = 0;
    set_resource_translation_context(resource, 0x02004000);
  }
  {
    u32 active_flags = *((u32 *) (arg0 + 0x20));
    if ((active_flags & 0x800) || (active_flags & 0x8000))
    {
      if ((*((s32 *) (arg0 + 0x30))) != 0)
      {
        u8 *src = get_current_collision_scene_record();
        u8 *dst = (u8 *)&D_0051CCD0;
        /* VU0 macro code */
        asm volatile {
          lqc2 vf1, 0(src)
          sqc2 vf1, 0(dst)
        }
        D_0051CCD0.lanes[3] = 1.0f;
        D_0047064C = (u8 *)&D_0051CCD0;
      }
      if (!((*((f32 *) (D_00470570 + 0x892C))) <= 0.0f))
      {
        exchange_render_packed_color_word(*((s32 *) (D_00470570 + 0x8928)));
        set_render_alpha_factor(*((f32 *) (D_00470570 + 0x892C)));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
      }
    }
  }
  set_descriptor_context_pointer(*((void **) descriptor));
  dispatch_descriptor_record_phase_callbacks(*((u8 **) (descriptor + 8)));
  {
    u32 post_flags = *((u32 *) (arg0 + 0x20));
    if ((post_flags & 0x800) || (post_flags & 0x8000))
    {
      D_0047064C = 0;
      if (!((*((f32 *) (D_00470570 + 0x892C))) <= 0.0f))
      {
        update_render_state_words(0, 0x8000, 0, 0, 0);
      }
    }
  }
}
