#include "m2c_prelude.h"

extern void FUN_0030b2e0(u8 *);
extern void FUN_0030bfc0(u8 *);
s32 build_render_node_from_source(s32 arg0, float arg1);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_00470994;
extern void FUN_0030c9c0();

void FUN_0030c8f0(void *arg0)
{
  s8 *new_var2;
  M2C_UNK *var_v1;
  s32 temp_a0;
  s32 temp_a0_2;
  void *temp_s0;
  void *temp_s2;
  void *new_var;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  FUN_0030bfc0(temp_s0);
  FUN_0030b2e0(temp_s0);
  if ((*((s16 *) (((s8 *) temp_s0) + 0))) != 5)
  {
    *((s16 *) (((s8 *) temp_s0) + 2)) = -1;
    *((s16 *) (((s8 *) temp_s0) + 0)) = 4;
    *((s16 *) (((s8 *) temp_s0) + 4)) = 2;
    temp_s2 = D_00470994;
    temp_a0 = *((s32 *) (((s8 *) temp_s2) + 0xC));
    D_00470704 = temp_a0;
    D_00470708 = 0;
    D_0047070C = 0x4000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x4000);
    D_00470238 = 0;
    temp_a0_2 = *((s32 *) ((new_var2 = (s16 *) (new_var = temp_s0)) + 0x64));
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
    }
    new_var2 = (s8 *) arg0;
    new_var2 = new_var2 + 0x1C;
    *((s32 *) (((s8 *) new_var) + 0x64)) = build_render_node_from_source(*(*((s32 **) (((s8 *) (*((void **) (((s8 *) temp_s2) + 8)))) + 0x14))), 0.0f);
    var_v1 = (void *) (&FUN_0030c9c0);
    if ((&FUN_0030c9c0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) new_var2) = var_v1;
  }
}





