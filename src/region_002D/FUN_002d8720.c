#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
extern u8 *D_00470934;

void FUN_002d8720(void)
{
  u8 *p = D_00470934;
  s32 index;
  *(s32 *)(p + 0x70) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0xd8), 0.0f);
  *(s32 *)(p + 0x90) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0x324), 0.0f);
  *(s32 *)(p + 0x94) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0x11c), 0.0f);
  *(s32 *)(p + 0x98) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0x120), 0.0f);
  *(s32 *)(p + 0x74) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0xfc), 0.0f);
  *(s32 *)(p + 0x78) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0x100), 0.0f);
  *(s32 *)(p + 0x7c) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0x104), 0.0f);
  *(s32 *)(p + 0x80) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 8) + 0x1C) + 0x108), 0.0f);
  index = **(s16 **)(p + 0x3d0) + 0x50;
  *(s32 *)(p + 0x84) = acquire_render_record_node(((s32 *)*(u8 **)(*(u8 **)(p + 8) + 0x1C))[index], 0.0f);
  index = **(s16 **)(p + 0x3d4) + 0x5d;
  *(s32 *)(p + 0x88) = acquire_render_record_node(((s32 *)*(u8 **)(*(u8 **)(p + 8) + 0x1C))[index], 0.0f);
  index = **(s16 **)(p + 0x3d8) + 0x58;
  *(s32 *)(p + 0x8c) = acquire_render_record_node(((s32 *)*(u8 **)(*(u8 **)(p + 8) + 0x1C))[index], 0.0f);
}
