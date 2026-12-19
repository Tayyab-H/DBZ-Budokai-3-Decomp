#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_0047090C;
void FUN_002b7c40(u8 *arg0)
{
  u8 *temp_s3;
  s32 temp_a0;
  int var_s2;
  s32 var_s1;
  u8 *var_s0;
  temp_s3 = D_0047090C;
  temp_a0 = *((s32 *) (temp_s3 + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  *((s32 *) (arg0 + 0)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + 0)), 0.0f);
  *((s32 *) (arg0 + 4)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + 12)), 0.0f);
  *((s32 *) (arg0 + 8)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + 24)), 0.0f);
  *((s32 *) (arg0 + 12)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + 160)), 0.0f);
  var_s2 = 0;
  var_s1 = 0;
  var_s0 = arg0;
  do
  {
    *((s32 *) (var_s0 + 0x10)) = acquire_render_record_node(*((s32 *) (((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + var_s1) + 0x4C)), 0.0f);
    var_s2 += 1;
    var_s1 += 4;
    var_s0 += 4;
  }
  while (var_s2 < 2);
  *((s32 *) (arg0 + 64)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + 36)), 0.0f);
  *((s32 *) (arg0 + 68)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + 48)), 0.0f);
  *((s32 *) (arg0 + 72)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x14))) + 4)), 0.0f);
  *((s32 *) (arg0 + 76)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x14))) + 28)), 0.0f);
  *((s32 *) (arg0 + 80)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x1C))) + 148)), 0.0f);
}

