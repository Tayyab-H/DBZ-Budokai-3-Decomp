#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context(s32, s32);
extern f32 D_00470190;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470940;
extern void FUN_002e2630();

void FUN_002e3110(u8 *arg0)
{
  s16 tmp[2];
  f32 *new_var;
  s32 temp_a0;
  s32 state;
  s8 index;
  u8 *temp_s0;
  u8 *temp_s2;
  temp_s0 = *((u8 **) (arg0 + 0x30));
  state = *((s8 *) (temp_s0 + 4));
  switch (state)
  {
    default:
      return;

    case 1:

    case 2:
      temp_s2 = D_00470940;
      temp_a0 = *((s32 *) (temp_s2 + 0xC));
      D_00470704 = temp_a0;
      D_0047070C = 0x6000;
      D_00470708 = 0;
      set_resource_translation_context(temp_a0, 0x6000);
      D_00470238 = 0;
    {
      f32 *p = new_var = (f32 *) tmp;
      *p = D_00470190;
    }
      temp_a0 = *((s32 *) (temp_s0 + 0x10));
      index = *((s8 *) (temp_s0 + 2));
      if (temp_a0)
    {
      collect_render_node_graph(temp_a0, 1);
    }
      *((s32 *) (temp_s0 + 0x10)) = acquire_render_record_node(*((s32 *) ((*((s32 *) ((*((u8 **) (temp_s2 + 8))) + 0x1C))) + (tmp[index] * 4))), 0.0f);
      temp_a0 = *((s32 *) (temp_s0 + 0x1C));
      if (temp_a0)
    {
      collect_render_node_graph(temp_a0, 1);
      *((s32 *) (temp_s0 + 0x1C)) = 0;
    }
      *((f32 *) (temp_s0 + 8)) = 30.0f;
      *((s8 *) (temp_s0 + 4)) = 4;
    {
      void *f;
      f = (&FUN_002e2630 == 0) ? (void *) 0 : (void *) &FUN_002e2630;
      *((void **) (arg0 + 0x1C)) = f;
    }

  }

}

