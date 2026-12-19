#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK set_resource_translation_context();
s32 build_render_node_from_source(s32 a, f32 b);
void advance_render_animation_node(s32 a, f32 b);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002655f0(void *arg0)
{
  f32 *new_var4;
  f32 temp_f1;
  s8 *new_var2;
  s32 temp_a0;
  s32 var_s1;
  unsigned int new_var3;
  var_s1 = *((s32 *) (((s8 *) arg0) + 0xC));
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  new_var2 = (s8 *) arg0;
  if (!((*((u16 *) (new_var2 + 0x32))) & 1))
  {
    if (var_s1 == 0)
    {
      *((s32 *) (new_var2 + 0xC)) = build_render_node_from_source(*((s32 *) (((s8 *) (*((s32 *) (((s8 *) (*((void **) (new_var2 + 0)))) + 0x14)))) + 0x10)), 0.0f);
      var_s1 = *((s32 *) (new_var2 + 0xC));
    }
    else
    {
      temp_f1 = *((f32 *) (new_var2 + 0x38));
      if (temp_f1 < 0.0f)
      {
        collect_render_node_graph(var_s1, 1);
        *((s32 *) (new_var2 + 0xC)) = build_render_node_from_source(*((s32 *) (((s8 *) (*((s32 *) (((s8 *) (*((void **) (new_var2 + 0)))) + 0x14)))) + 0x14)), 0.0f);
        new_var3 = 1;
        *((u16 *) (new_var2 + 0x32)) = (u16) ((*((u16 *) (new_var2 + 0x32))) | new_var3);
        var_s1 = *((s32 *) (new_var2 + 0xC));
      }
      else
      {
        ;
        *((f32 *) (new_var2 + 0x38)) = (f32) (temp_f1 - 1.0f);
      }
    }
  }
  advance_render_animation_node(var_s1, 1.0f);
  collect_render_queue_records(var_s1);
}
