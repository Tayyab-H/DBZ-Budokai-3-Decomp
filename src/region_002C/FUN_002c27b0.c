#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK FUN_002c0860();
M2C_UNK FUN_003105b0();
void advance_render_animation_node(unsigned int arg0, float arg1);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void FUN_002c2560();

void FUN_002c27b0(void *arg0)
{
  void (*var_v1)();
  s32 temp_a0;
  s32 temp_a0_2;
  unsigned int temp_s2;
  void *temp_s0;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + (4 & 0xFFFFFFFFFFFFFFFFu)));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) temp_s0) + 4));
  D_00470704 = temp_a0_2;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_2, 0x2000);
  D_00470238 = 0;
  temp_s2 = *((s32 *) (((s8 *) temp_s0) + 8));
  if (temp_s2 != 0)
  {
    advance_render_animation_node(temp_s2, 1.0f);
    collect_render_queue_records(temp_s2);
  }
  FUN_002c0860(temp_s0);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  FUN_003105b0();
  var_v1 = &FUN_002c2560;
  temp_s2 = (*((u8 *) (((s8 *) temp_s0) + 0xAC))) + 1;
  *((u8 *) (((s8 *) temp_s0) + 0xAC)) = (u8) temp_s2;
  *((s32 *) (((s8 *) temp_s0) + (temp_a0 = 0xC4))) = 0x41F00000;
  *((s8 *) (((s8 *) temp_s0) + 0xAF)) = 9;
  if (&FUN_002c2560 == 0) {
    var_v1 = 0;
  } else {
    var_v1 = &FUN_002c2560;
  }
  *((void (**)()) (((s8 *) arg0) + 0x1C)) = var_v1;
}








