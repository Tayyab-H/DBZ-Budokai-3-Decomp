#include "m2c_prelude.h"

s32 build_render_node_from_source(int, float);
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002ebac0(u8 *arg0)
{
  s32 temp_a0;
  int var_s2;
  s32 var_s1;
  u8 *var_s0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  var_s2 = 0;
  var_s1 = 0;
  var_s0 = arg0;
  do
  {
    u8 *ptr = *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = *((u8 **) (((s8 *) ptr) + 0x14));
    *((s32 *) (((s8 *) var_s0) + 0x28)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + var_s1 + 0x1C)), 0.0f);
    var_s2 += 1;
    var_s1 += 4;
    var_s0 += 4;
  }
  while (var_s2 < 7);
  {
    u8 *ptr = *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = *((u8 **) (((s8 *) ptr) + 0x14));
    *((s32 *) (((s8 *) arg0) + 0x14)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 8)), 0.0f);
  }
  {
    u8 *ptr = *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = *((u8 **) (((s8 *) ptr) + 0x14));
    *((s32 *) (((s8 *) arg0) + 0x18)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0xC)), 0.0f);
  }
  {
    u8 *ptr = *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = *((u8 **) (((s8 *) ptr) + 0x14));
    *((s32 *) (((s8 *) arg0) + 0x1C)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0x10)), 0.0f);
  }
  {
    u8 *ptr = *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = *((u8 **) (((s8 *) ptr) + 0x14));
    *((s32 *) (((s8 *) arg0) + 0x20)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0x14)), 0.0f);
  }
  {
    u8 *ptr = *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = *((u8 **) (((s8 *) ptr) + 0x14));
    *((s32 *) (((s8 *) arg0) + 0x24)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0x18)), 0.0f);
  }
}
