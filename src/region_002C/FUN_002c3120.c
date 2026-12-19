#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK FUN_002c0860();
M2C_UNK FUN_002c15e0();
void advance_render_animation_node(void *a, f32 f);
void collect_render_queue_records(void *a);
void flush_render_queue_records();
void set_resource_translation_context(s32 a, s32 b);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void FUN_002c2ff0();

void FUN_002c3120(u8 *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f1;
  s32 temp_a0;
  u8 *temp_s2;
  s32 temp_s1;

  temp_s2 = *((u8 **) (arg0 + 0x30));
  temp_a0 = *((s32 *) (temp_s2 + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  temp_a0 = *((s32 *) (temp_s2 + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  temp_s1 = *((s32 *) (temp_s2 + 8));
  if (temp_s1 != 0)
  {
    advance_render_animation_node((void *) temp_s1, 1.0f);
    collect_render_queue_records((void *) temp_s1);
  }
  FUN_002c0860(temp_s2);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_f1 = *((f32 *) (temp_s2 + 0xC4)) - D_004703BC;
  *((f32 *) (temp_s2 + 0xC4)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((f32 *) (temp_s2 + 0xC4)) = 30.0f;
    *((s8 *) (temp_s2 + 0xAF)) = 5;
    FUN_002c15e0(temp_s2);
    var_v1 = &FUN_002c2ff0;
    if ((&FUN_002c2ff0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (arg0 + 0x1C)) = var_v1;
  }
}
