#include "m2c_prelude.h"

s32 acquire_render_record_node(f32 f, s32 p);
M2C_UNK collect_render_node_graph();
extern void *D_004708B4;

void FUN_0029a090(void)
{
  s32 temp_a0;
  s32 new_var;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 var_s1;
  s32 new_var2;
  temp_a0 = *((s32 *) (((s8 *) D_004708B4) + 0x90));
  if (temp_a0 != 0)
  {
    collect_render_node_graph(temp_a0, 1);
  }
  *((s32 *) (((s8 *) D_004708B4) + 0x90)) = acquire_render_record_node(0.0f, *((s32 *) (((s8 *) (*((void **) (((s8 *) (*((s32 *) (((s8 *) D_004708B4) + 0x5C)))) + 0x1C)))) + 0x54)));
  temp_a0_2 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) D_004708B4) + 0x94));
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  *((s32 *) (((s8 *) D_004708B4) + 0x94)) = acquire_render_record_node(0.0f, *((s32 *) (((s8 *) (*((void **) (((s8 *) (*((s32 *) (((s8 *) D_004708B4) + 0x5C)))) + 0x1C)))) + 0x58)));
  temp_a0_3 = *((s32 *) (((s8 *) D_004708B4) + 0x98));
  if (temp_a0_3 != 0)
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  new_var = acquire_render_record_node(0.0f, *((s32 *) (((s8 *) (*((void **) (((s8 *) (*((s32 *) (((s8 *) D_004708B4) + 0x5C)))) + 0x1C)))) + 0x9C)));
  var_s1 = 0;
  temp_a0_2 = 0;
  *((s32 *) (((s8 *) D_004708B4) + 0x98)) = new_var;
  do
  {
    temp_a0_4 = *((s32 *) (((s8 *) (((s8 *) D_004708B4) + temp_a0_2)) + 0x9C));
    if (temp_a0_4 != 0)
    {
      collect_render_node_graph(temp_a0_4, 1);
    }
    new_var2 = acquire_render_record_node(0.0f, *((s32 *) (((s8 *) (*((void **) (((s8 *) (*((s32 *) (((s8 *) D_004708B4) + 0x5C)))) + 0x1C)))) + 0x44)));
    var_s1 += 1;
    *((s32 *) (((s8 *) (((s8 *) D_004708B4) + temp_a0_2)) + 0x9C)) = new_var2;
    temp_a0_2 += 4;
  }
  while (var_s1 < 0x40);
}
