#include "m2c_prelude.h"

void FUN_0013b500(s32);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 exchange_render_packed_color_word(s32);
u8 *get_current_collision_scene_record(void);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void rotate_loaded_vu_matrix_pair_about_z(f32);
void set_render_alpha_factor(f32);
void set_resource_translation_context(u8 *, s32);
s32 update_render_state_token_pair(s32, u32);
void update_render_state_words(s32, s32, s32, s32, s32);
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 *D_0047064C;
extern union { u128 quad; f32 lanes[4]; } D_0051CCD0;

void FUN_001f1ce0(u8 *arg0)
{
  s32 temp_v0;
  u8 *temp_s0;
  u8 *src;
  u8 *dst;
  D_00470238 = 0;
  temp_s0 = arg0 + 0x30;
  set_resource_translation_context(*((u8 **) (arg0 + 0x54)), 0x02003000);
  {
    u32 temp_v1 = *((u32 *) (arg0 + 0x20));
    if ((temp_v1 & 0x800) || (temp_v1 & 0x8000))
    {
      if ((*((s32 *) (arg0 + 0x30))) != 0)
      {
        src = get_current_collision_scene_record();
        dst = (u8 *)&D_0051CCD0;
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
  push_vu_register_state(0);
  src = temp_s0 + 0x10;
  /* VU0 macro code */
  asm volatile {
    lqc2 vf1, 0(src)
    vmulax.xyzw ACC, vf28, vf1x
    vmadday.xyzw ACC, vf29, vf1y
    vmaddaz.xyzw ACC, vf30, vf1z
    vmaddw.xyzw vf31, vf31, vf0w
  }
  FUN_0013b500(0x4000);
  rotate_loaded_vu_matrix_pair_about_z(*((f32 *) (temp_s0 + 0x20)));
  temp_v0 = update_render_state_token_pair(0, 0);
  update_render_state_token_pair(0, (temp_v0 & (~0x300F)) | 0x3001);
  dispatch_descriptor_record_phase_callbacks(*((u8 **) (temp_s0 + 0x28)));
  update_render_state_token_pair(0, temp_v0);
  pop_vu_register_states(1);
  {
    u32 temp_a0 = *((u32 *) (arg0 + 0x20));
    if ((temp_a0 & 0x800) || (temp_a0 & 0x8000))
    {
      D_0047064C = 0;
      if (!((*((f32 *) (D_00470570 + 0x892C))) <= 0.0f))
      {
        update_render_state_words(0, 0x8000, 0, 0, 0);
      }
    }
  }
}
