#include "m2c_prelude.h"

s32 FUN_0022bf80();
M2C_UNK advance_render_animation_node(s32 arg0, float arg1);
M2C_UNK set_resource_translation_context();
extern void *D_004573F4[4];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_00470958;

void FUN_002eaa80(void)
{
  s32 temp_a0;
  void *temp_s0;
  s8 *new_var;
  temp_s0 = D_00470958;
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x54));
  D_00470704 = temp_a0;
  D_0047070C = 0x05000000;
  D_00470708 = 0;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x05000000);
  new_var = (s8 *) temp_s0;
  D_00470238 = 0;
  advance_render_animation_node(*((s32 *) (new_var + 4)), 1.0f);
  if (FUN_0022bf80(*((s32 *) (new_var + 4))) == 0xFF)
  {
    ((void (*)(void))D_004573F4[0])();
  }
}


