#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
void advance_render_animation_node(s32, float);
M2C_UNK append_render_queue_record();
s32 build_render_node_from_source(s32, float);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470970;
extern u16 D_00492FCE[];
extern s8 D_004B4B63[];
extern void FUN_002f4e40();

void FUN_002f4f70(u8 *arg0)
{
  s8 *var_v1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_s0_2;
  s32 var_s2;
  u8 *temp_s0;
  u8 *temp_s0_3;
  u8 *temp_s3;
  u8 *var_s0;
  u8 *var_s1;
  temp_s3 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_s0 = D_00470970;
  FUN_00133b50(0, 0);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x6000);
  var_s0 = ((s8 *) D_00470970) + 0xC;
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) var_s0);
  D_00470708 = 0;
  D_00470704 = temp_a0_2;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_2, 0x6000);
  D_00470238 = 0;
  temp_s0_2 = *((s32 *) (((s8 *) temp_s3) + 0));
  if (temp_s0_2 != 0)
  {
    advance_render_animation_node(temp_s0_2, 1.0f);
    collect_render_queue_records(temp_s0_2);
  }
  var_s2 = 0;
  if ((*((s16 *) (((s8 *) temp_s3) + 0xC0))) == 2)
  {
    var_s1 = temp_s3;
    var_s0 = temp_s3;
    do
    {
      if ((*((u16 *) (((s8 *) var_s1) + 0xC2))) != 0xFFFF)
      {
        append_render_queue_record(*((s32 *) (((s8 *) var_s0) + 4)));
      }
      var_s2 += 1;
      var_s1 += 2;
      var_s0 += 4;
    }
    while (var_s2 < 0x24);
  }
  flush_render_queue_records();
  var_v1 = (s8 *) temp_s3;
  if ((*(u16 *) (((u8 *) D_00492FCE) + ((*D_004B4B63) * 0xB8))) & 0x5000)
  {
    temp_s0_3 = D_00470970;
    temp_a0_3 = *((s32 *) (((s8 *) temp_s0_3) + 0xC));
    D_00470704 = temp_a0_3;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_3, 0x6000);
    D_00470238 = 0;
    D_00470238 = 0;
    temp_a0_4 = *((s32 *) (((s8 *) temp_s3) + 0));
    if (temp_a0_4 != 0)
    {
      collect_render_node_graph(temp_a0_4, 1);
    }
    *((s32 *) (((s8 *) temp_s3) + 0)) = build_render_node_from_source(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s0_3) + 8)))) + 0x14)))) + 4)), 0.0f);
    *((s16 *) (var_v1 + 0xC0)) = 3;
    *((s32 *) (((s8 *) temp_s3) + 0xBC)) = 0x41F00000;
    var_v1 = &FUN_002f4e40;
    *(s8 **)(arg0 + 0x1C) = (var_v1 == 0) ? 0 : var_v1;
  }
}









