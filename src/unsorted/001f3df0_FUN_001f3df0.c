#include "m2c_prelude.h"
u8 *get_current_collision_scene_record(void);
s32 exchange_render_packed_color_word(s32);
void set_render_alpha_factor(f32);
void update_render_state_words(s32,s32,s32,s32,s32);
extern u8 *D_00470570;
extern u8 *D_0047064C;
extern union { u128 quad; f32 lanes[4]; } D_0051CCD0;
void FUN_001f3df0(u8 *arg0)
{
  u8 *src;
  u8 *dst;
  {
    u32 flags = *(u32 *)(arg0 + 0x20);
    if ((flags & 0x800) || (flags & 0x8000))
    {
      if (*(s32 *)(arg0 + 0x30))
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
      if (!((*((f32 *) (((u8 *) D_00470570) + 0x892C))) <= 0.0f))
      {
        exchange_render_packed_color_word(*((s32 *) (((u8 *) D_00470570) + 0x8928)));
        set_render_alpha_factor(*((f32 *) (((u8 *) D_00470570) + 0x892C)));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
      }
    }
  }
}
