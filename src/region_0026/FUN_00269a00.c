#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
void build_and_dispatch_render_records_from_source_graph(s32 a, s32 b, f32 c);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_004707E0;

void FUN_00269a00(void)
{
  s32 temp_a0;
  void *temp_s0;
  temp_a0 = *((s32 *) (((s8 *) D_004707E0) + 0x28));
  D_00470704 = temp_a0;
  D_0047070C = 0x11401000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x11401000);
  D_00470238 = 0;
  queue_zbuf_register_update(0, 1);
  temp_s0 = *((void **) (((s8 *) D_004707E0) + 0x24));
  push_render_state_record(0);
  load_default_render_state_record(0);
  build_and_dispatch_render_records_from_source_graph(*(((s32 *) (*((s32 *) (((s8 *) temp_s0) + 0x14)))) + ((s32) (*((s32 *) (((s8 *) D_004707E0) + 0x60))))), 1, (f32)*((s32 *) (((s8 *) D_004707E0) + 0x68)) * D_004703BC);
  pop_render_state_record();
  queue_zbuf_register_update(0, 0);
  FUN_00133b50(0, 0);
}

