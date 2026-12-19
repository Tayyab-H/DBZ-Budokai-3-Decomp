#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002ee4d0(void *arg0)
{
  s8 *p = (s8 *)arg0;
  s32 temp_a0;
  temp_a0 = *(s32 *)(p + 0x240);
  D_00470704 = temp_a0;
  D_0047070C = 0x4000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x4000);
  D_00470238 = 0;
  *(s32 *)(p + 0x5C) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x23C) + 0x14) + 4), 0.0f);
  *(s32 *)(p + 0x60) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x23C) + 0x14) + 0x10), 0.0f);
  *(s32 *)(p + 0x64) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x23C) + 0x1C) + 0x24), 0.0f);
  *(s32 *)(p + 0x68) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x23C) + 0x1C) + 0x28), 0.0f);
  *(s32 *)(p + 0x6C) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x23C) + 0x1C) + 0x34), 0.0f);
  *(s32 *)(p + 0x70) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x23C) + 0x1C) + 0x38), 0.0f);
  *(s32 *)(p + 0x74) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x23C) + 0x14)), 0.0f);
}
