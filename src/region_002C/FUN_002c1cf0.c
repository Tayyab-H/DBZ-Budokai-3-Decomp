#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
s64 FUN_0027dab0();
M2C_UNK FUN_0027e120();
M2C_UNK FUN_002c0750();
M2C_UNK FUN_002c0860();
M2C_UNK FUN_002c1320();
void advance_render_animation_node(s32, float);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void FUN_002c2ff0();

void FUN_002c1cf0(void *arg0)
{
  s8 *new_var;
  void (*var_v1)();
  s32 temp_a0;
  short new_var2;
  s32 temp_a0_2;
  s32 temp_s2;
  unsigned int temp_a1;
  void *temp_s0;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + (4 & 0xFFFFFFFFu)));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) temp_s0) + 4));
  D_00470704 = temp_a0_2;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_2, 0x2000);
  D_00470238 = 0;
  temp_s2 = *((s32 *) (((s8 *) temp_s0) + 8));
  if (temp_s2)
  {
    advance_render_animation_node(temp_s2, 1.0f);
    collect_render_queue_records(temp_s2);
  }
  FUN_002c0860(temp_s0);
  flush_render_queue_records();
  new_var = (s8 *) temp_s0;
  FUN_00133b50(0, 0);
  if ((((s64) (FUN_0027dab0(*((s32 *) (new_var + 0xA0))) << 0x38)) >> 0x38) < 7)
  {
    return;
  }
  {
    FUN_0027e120(*((s32 *) (new_var + 0xA0)));
    *((s32 *) (new_var + 0xA0)) = 0;
    temp_a1 = ((*((u8 *) (new_var + 0xAC))) & 0xFFFFu) - 1;
    *((u8 *) (new_var + 0xAC)) = temp_a1;
    *((s32 *) (new_var + 0xC4)) = 0x41F00000;
    *((s8 *) (((s8 *) temp_s0) + 0xAF)) = 5;
    FUN_002c0750(temp_s0, temp_a1);
    FUN_002c1320(temp_s0);
    var_v1 = &FUN_002c2ff0;
    if (FUN_002c2ff0 == 0)
    {
      var_v1 = 0;
    }
    else
    {
      var_v1 = FUN_002c2ff0;
    }
    *((void (**)()) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}






