#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
void advance_render_animation_node(s32 arg, f32 step);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047099C;
typedef void (*RenderCallback)(void);
extern void FUN_0030f420(void);

void FUN_0030f560(void *arg0)
{
  s8 *new_var;
  RenderCallback callback;
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  void *temp_s0;
  void *temp_s1;
  temp_s1 = *((void **) (((s8 *) arg0) + 0x30));
  temp_s0 = D_0047099C;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x6000;
  new_var = (s8 *) temp_s1;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x6000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (new_var + 0));
  if (temp_a0_2 != 0)
  {
    advance_render_animation_node(temp_a0_2, 1.0f);
    collect_render_queue_records(*((s32 *) (new_var + 0)));
  }
  temp_a0_3 = *((s32 *) (new_var + 4));
  if (temp_a0_3 != 0)
  {
    advance_render_animation_node(temp_a0_3, 1.0f);
    collect_render_queue_records(*((s32 *) (new_var + 4)));
  }
  temp_f1 = (*((f32 *) (new_var + 0x10))) - D_004703BC;
  *((f32 *) (new_var + 0x10)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    callback = FUN_0030f420;
    *(RenderCallback *)((u8 *)arg0 + 0x1C) = callback == 0 ? 0 : callback;
  }
}
