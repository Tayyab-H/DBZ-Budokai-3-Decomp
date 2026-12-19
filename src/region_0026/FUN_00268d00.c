#include "m2c_prelude.h"

M2C_UNK FUN_00267e00();
M2C_UNK FUN_00268170();
M2C_UNK FUN_00269730();
M2C_UNK FUN_002805b0();
void advance_render_animation_node(s32 node, f32 step);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004707DC;

void FUN_00268d00(u8 *arg0)
{
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_s1;
  s32 temp_s3;
  s32 temp_s3_2;
  s32 var_s2_2;
  u8 *temp_s0;
  s32 var_s2;
  u8 *var_s1;
  u8 *var_s1_2;
  temp_s0 = *((u8 **)(arg0 + 0x30));
  temp_a0 = *((s32 *)(D_004707DC + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  temp_s1 = *((s32 *)(temp_s0 + 0));
  if (temp_s1 != 0)
  {
    advance_render_animation_node(temp_s1, 1.0f);
    collect_render_queue_records(temp_s1);
  }
  var_s2 = 0;
  var_s1 = temp_s0;
  do
  {
    temp_s3 = *((s32 *)(var_s1 + 0x2C));
    if (temp_s3 != 0)
    {
      advance_render_animation_node(temp_s3, 1.0f);
      collect_render_queue_records(temp_s3);
    }
    var_s2 += 1;
    var_s1 += 4;
  }
  while (var_s2 < 2);
  FUN_00268170(temp_s0);
  FUN_00267e00(temp_s0);
  var_s2_2 = 0;
  var_s1_2 = temp_s0;
  do
  {
    temp_s3_2 = *((s32 *)(var_s1_2 + 4));
    if (temp_s3_2 != 0)
    {
      advance_render_animation_node(temp_s3_2, 1.0f);
      collect_render_queue_records(temp_s3_2);
    }
    var_s2_2 += 1;
    var_s1_2 += 4;
  }
  while (var_s2_2 < 2);
  flush_render_queue_records();
  temp_f1 = *((f32 *)(temp_s0 + 0x48)) - D_004703BC;
  *((f32 *)(temp_s0 + 0x48)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    FUN_002805b0(0, *((s8 *)(temp_s0 + 0x53)));
    FUN_00269730();
  }
}
