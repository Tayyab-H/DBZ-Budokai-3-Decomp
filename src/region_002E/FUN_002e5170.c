#include "m2c_prelude.h"

s32 build_render_node_from_source(s32, float);
s32 acquire_render_record_node(s32, float);
void FUN_002e5260(void *);
M2C_UNK set_resource_translation_context(s32, s32);
extern u8 D_0046F4B8[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002e5170(void *arg0)
{
  s8 *p = (s8 *)arg0;
  s32 temp_a0;
  temp_a0 = *(s32 *)(p + 0x4);
  D_00470704 = temp_a0;
  D_0047070C = 0x7000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x7000);
  D_00470238 = 0;
  *(s32 *)(p + 0x10) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x0) + 0x14) + 12), 0.0f);
  *(s32 *)(p + 0x14) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x0) + 0x14) + 0x10), 0.0f);
  *(s32 *)(p + 0x18) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x0) + 0x14) + 0x8), 0.0f);
  *(s32 *)(p + 0x1c) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x0) + 0x14) + 0x18), 0.0f);
  *(s32 *)(p + 0x20) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x0) + 0x1C) + D_0046F4B8[*(s16 *)(p + 0xF0)] * 4), 0.0f);
  *(s32 *)(p + 0x24) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x0) + 0x14) + 0x24), 0.0f);
  FUN_002e5260(arg0);
}
