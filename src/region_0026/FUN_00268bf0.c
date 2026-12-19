#include "m2c_prelude.h"

M2C_UNK FUN_00267e00();
M2C_UNK FUN_00268170();
void advance_render_animation_node(s32 node, float step);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004707DC;

void FUN_00268bf0(u8 *arg0)
{
  s32 *new_var[2];
  s32 temp_a0;
  s32 temp_s1;
  s32 temp_s2;
  s32 temp_s3;
  s32 var_s1_2;
  s32 var_s2;
  new_var[1] = *((s32 **) (arg0 + 0x30));
  temp_a0 = *((s32 *) (D_004707DC + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  temp_s1 = *new_var[1];
  if (temp_s1 != 0)
  {
    advance_render_animation_node(temp_s1, 1.0f);
    collect_render_queue_records(temp_s1);
  }
  var_s2 = 0;
  new_var[0] = new_var[1];
  do
  {
    temp_s3 = *((s32 *) (((u8 *) new_var[0]) + 0x2C));
    if (temp_s3 != 0)
    {
      advance_render_animation_node(temp_s3, 1.0f);
      collect_render_queue_records(temp_s3);
    }
    var_s2 += 1;
    new_var[0] += 1;
  }
  while (var_s2 < 2);
  FUN_00268170(new_var[1]);
  FUN_00267e00(new_var[1]);
  var_s1_2 = 0;
  do
  {
    temp_s2 = new_var[1][1];
    if (temp_s2 != 0)
    {
      advance_render_animation_node(temp_s2, 1.0f);
      collect_render_queue_records(temp_s2);
    }
    var_s1_2 += 1;
    new_var[1] += 1;
  }
  while (var_s1_2 < 2);
  flush_render_queue_records();
}

