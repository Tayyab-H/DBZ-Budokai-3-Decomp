#include "m2c_prelude.h"

s32 FUN_0022bf80(s32);
void advance_render_animation_node(s32, float);
s32 build_render_node_from_source(s32, float);
void collect_render_node_graph(s32, s32);
void collect_render_queue_records(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004707DC;

void FUN_00268170(u8 *arg0)
{
  u8 *temp_s3;
  s32 var_s2;
  s32 temp_a0;
  s32 temp_v0;
  s32 var_s1;
  u8 *var_s0;
  temp_s3 = D_004707DC;
  temp_a0 = *((s32 *) (temp_s3 + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  var_s1 = 0;
  var_s0 = arg0;
  do
  {
    var_s2 = *((s32 *) (var_s0 + 0xC));
    if (var_s2 != 0)
    {
      switch (var_s1)
      {
        case 0:
          if ((!(arg0[0x55] & 1)) && (FUN_0022bf80(var_s2) == 0xFF))
        {
          collect_render_node_graph(var_s2, 1);
          temp_v0 = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x14))) + 4)), 0.0f);
          *((s32 *) (var_s0 + 0xC)) = temp_v0;
          var_s2 = temp_v0;
          arg0[0x55] |= 1;
        }
          break;

        case 1:
          if ((!(arg0[0x55] & 2)) && (FUN_0022bf80(var_s2) == 0xFF))
        {
          collect_render_node_graph(var_s2, 1);
          temp_v0 = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 8))) + 0x14))) + 0xC)), 0.0f);
          *((s32 *) (var_s0 + 0xC)) = temp_v0;
          var_s2 = temp_v0;
          arg0[0x55] |= 2;
        }
          break;

      }

      advance_render_animation_node(var_s2, 1.0f);
      collect_render_queue_records(var_s2);
    }
    var_s1++;
    var_s0 += 4;
  }
  while (var_s1 < 4);
}

