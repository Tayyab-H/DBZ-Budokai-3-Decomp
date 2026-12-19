#include "m2c_prelude.h"

M2C_UNK enqueue_render_graph_record();
M2C_UNK retire_tcb_record();
extern u8 *D_0046FDFC;
extern s32 D_0058BAE0[];

void FUN_00224f90(void)
{
  u8 *temp_a0;
  s8 *new_var3;
  u8 *temp_s0;
  u8 *temp_v1;
  s8 *new_var;
  unsigned int new_var2;
  temp_s0 = D_0046FDFC;
  new_var = (s8 *) temp_s0;
  *((s32 *) (((s8 *) temp_s0) + 0xE30)) = (s32) ((*((s32 *) (new_var + 0xE30))) & (~1));
  enqueue_render_graph_record(*D_0058BAE0, 1);
  *D_0058BAE0 = (new_var2 = 0);
  temp_v1 = *((u8 **) (new_var + 0xEF0));
  if (temp_v1 != ((u8 *) 0))
  {
    new_var3 = ((s8 *) temp_v1) + 0x30;
    temp_a0 = *((u8 **) (temp_v1 + 0x30));
    if (temp_a0 != ((u8 *) 0))
    {
      retire_tcb_record(temp_a0);
    }
    retire_tcb_record(*((u8 **) (((s8 *) temp_s0) + 0xEF0)));
    *((u8 **) (new_var + 0xEF0)) = (*((u8 **) new_var3) = (u8 *) 0);
  }
}





