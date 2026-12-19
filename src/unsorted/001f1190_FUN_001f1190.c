#include "m2c_prelude.h"

s32 process_resource_transform_object(const void *);
void queue_zbuf_register_update(u32, u32);
void copy_global_render_float_quad(const void *);
void set_global_float_quad(f32,f32,f32,f32);
void FUN_0012f2c0(void);
s32 push_vu_register_state(const void *);
s32 pop_vu_register_states(u32);
s32 exchange_render_packed_color_word(s32);
u8 *get_current_collision_scene_record(void);
void set_render_alpha_factor(f32);
void set_resource_translation_context(u8 *, s32);
void update_render_state_words(s32, s32, s32, s32, s32);
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 *D_0047064C;
extern union { u128 quad; f32 lanes[4]; } D_0051CCD0;

void FUN_001f1190(u8 *arg0)
{
  u8 *record = arg0 + 0x30;
  D_00470238 = 0;
  set_resource_translation_context(*((u8 **) (arg0 + 0x38)), 0x02005000);
  queue_zbuf_register_update(0, 0);
  {
    u32 flags = *((u32 *) (arg0 + 0x20));
    if ((flags & 0x800) || (flags & 0x8000))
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
  /* The phase callbacks can update the live descriptor flags. */
  push_vu_register_state(0);
  {
    const void *transform = record + 0x20;
    /* VU0 macro code */
    asm volatile {
      lqc2 vf1, 0(transform)
      vmulax.xyzw acc, vf28, vf1x
      vmadday.xyzw acc, vf29, vf1y
      vmaddaz.xyzw acc, vf30, vf1z
      vmaddw.xyzw vf31, vf31, vf0w
    }
  }
  if (D_0047064C)
  {
    update_render_state_words(0x700, 0, 0, 0x300, 0);
    copy_global_render_float_quad(D_0047064C);
  }
  process_resource_transform_object(*(const void **)(record + 0x14));
  pop_vu_register_states(1);
  {
    u32 flags = *((u32 *) (arg0 + 0x20));
    if ((flags & 0x800) || (flags & 0x8000))
    {
      D_0047064C = 0;
      if (!((*((f32 *) (D_00470570 + 0x892C))) <= 0.0f))
      {
        update_render_state_words(0, 0x8000, 0, 0, 0);
      }
    }
  }
  set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
  update_render_state_words(0x700, 0, 0, 0, 0);
  queue_zbuf_register_update(0, 1);
  FUN_0012f2c0();
}
