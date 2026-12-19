#include "m2c_prelude.h"

M2C_UNK FUN_0028ec50();
s32 acquire_render_record_node(f32 zero_f, s32 node);
M2C_UNK collect_render_node_graph();
s32 register_tcb();
M2C_UNK retire_tcb_record();
extern void *D_004708B4;
extern void FUN_0029a4f0();
extern u8 D_0046BBB0[];

void FUN_0029ace0(s32 arg0, s32 arg1, s8 arg2)
{
  s32 temp_a0;
  s32 node;
  s32 new_var4;
  s32 temp_a0_2;
  s32 *rec;
  s32 *g58;

  *((s8 *) (((s8 *) D_004708B4) + 0x1B0)) = arg2;
  *((s32 *) (((s8 *) D_004708B4) + 0x1B4)) = arg0;
  *((s32 *) (((s8 *) D_004708B4) + 0x1B8)) = arg1;
  *((s8 *) (((s8 *) D_004708B4) + 0x1B2)) = 0;
  if ((*((s8 *) (((s8 *) D_004708B4) + 0x1B1))) == 1)
  {
    *((s8 *) (((s8 *) D_004708B4) + 0x1B1)) = 2;
  }
  temp_a0 = *((s32 *) (((s8 *) D_004708B4) + 0x24));
  if (temp_a0 != 0)
  {
    retire_tcb_record(temp_a0);
  }
  *((s32 *) (((s8 *) D_004708B4) + 0x24)) = register_tcb(&FUN_0029a4f0, 0, arg0, 2, arg1, D_0046BBB0);
  if ((*((s8 *) (((s8 *) D_004708B4) + 0x1B1))) == 2)
  {
    temp_a0_2 = *((s32 *) (((s8 *) D_004708B4) + 0x68));
    node = *((s32 *) (((s8 *) D_004708B4) + 0x24));
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
    }
    g58 = *((s32 **) (((s8 *) D_004708B4) + 0x58));
    rec = *((s32 **) (((s8 *) g58) + 0x1C));
    new_var4 = acquire_render_record_node(0.0f, *rec);
    *((s32 *) (((s8 *) D_004708B4) + 0x68)) = new_var4;
    FUN_0028ec50(node, ((u8 *) D_004708B4) + 0x68, *((s32 *) (((s8 *) D_004708B4) + 0x60)), 0x500000, 0, 0);
  }
}
