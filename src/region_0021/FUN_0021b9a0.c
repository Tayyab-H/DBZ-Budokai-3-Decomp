#include "m2c_prelude.h"

M2C_UNK FUN_0021b1e0();
void advance_render_animation_node(s32 a, f32 b);
M2C_UNK set_resource_translation_context();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern void *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_0021b9a0(void)
{
  s32 temp_a0;
  s32 *p;
  void *temp_s0;
  void *temp_v1;
  temp_s0 = D_0046FDFC;
  if ((*((s32 *) (((s8 *) D_00470570) + 0x88EC))) == 0)
  {
    temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0xE64));
    D_00470708 = 0;
    D_00470704 = temp_a0;
    D_0047070C = 0x04001000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04001000);
    D_00470238 = 0;
    D_00470238 = 0;
    temp_v1 = *((void **) (((s8 *) temp_s0) + 0xEE8));
    if (temp_v1 != ((void *) 0))
    {
      p = (s32 *) (((s8 *) temp_v1) + 0x30);
      if (p[0] != 0)
      {
        advance_render_animation_node(p[0], 1.0f);
      }
      if (p[1] != 0)
      {
        advance_render_animation_node(p[1], 1.0f);
      }
    }
    if ((*((s32 *) (((s8 *) temp_s0) + 0xDF8))) != 0)
    {
      FUN_0021b1e0();
    }
  }
}
