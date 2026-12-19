#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
M2C_UNK FUN_00143f20(s32, s32, f32);
M2C_UNK advance_render_animation_node(s32, f32);
M2C_UNK collect_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708D0;
extern M2C_UNK D_00492FCE[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];

void FUN_002a6fd0(void)
{
  s32 a0;
  s32 a1;
  s32 v1;
  s32 node;
  u8 *s;
  s = D_004708D0;
  if (*(u16 *) ((u8 *) D_00492FCE + (*D_004B4B63) * 0xB8) & 0x50)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 2, 0);
    }
    *((s32 *) (s + 0x7C)) = *((s32 *) (s + 0x7C)) + 1;
    *((s32 *) (s + 0x7C)) = *((s32 *) (s + 0x7C)) & 1;
  }
  v1 = *((s32 *) (s + 0x14)) + 0xC0000000;
  if (*((s32 *) (s + 0x7C)) == 0)
  {
    a0 = *((s32 *) (s + 0x78));
    a1 = (v1 << 9) + 0x890000;
    D_00470704 = a0;
    D_0047070C = a1;
    D_00470708 = 0;
    set_resource_translation_context(a0, a1);
    D_00470238 = 0;
    node = *((s32 *) (s + 0x88));
    push_render_state_record(0);
    push_render_state_record(0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    pop_render_state_record();
    return;
  }
  a0 = *((s32 *) (s + 0x78));
  a1 = (v1 << 9) + 0x890000;
  D_00470704 = a0;
  D_0047070C = a1;
  D_00470708 = 0;
  set_resource_translation_context(a0, a1);
  D_00470238 = 0;
  node = *((s32 *) (s + 0x8C));
  push_render_state_record(0);
  push_render_state_record(0);
  advance_render_animation_node(node, 1.0f);
  pop_render_state_record();
  collect_render_queue_records(node);
  pop_render_state_record();
}





