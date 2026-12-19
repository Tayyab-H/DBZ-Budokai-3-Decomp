#include "m2c_prelude.h"

void advance_render_animation_node(s32 arg0, float arg1);
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_00470958;

void FUN_002ea8f0(void)
{
  s32 temp_a0;
  void *temp_s0;
  temp_s0 = D_00470958;
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x54));
  D_00470704 = temp_a0;
  D_0047070C = 0x05000000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x05000000);
  D_00470238 = 0;
  advance_render_animation_node(*((s32 *) (((s8 *) temp_s0) + 4)), 1.0f);
}


