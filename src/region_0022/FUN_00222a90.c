#include "m2c_prelude.h"

M2C_UNK FUN_00224680();
M2C_UNK FUN_002249b0();
M2C_UNK FUN_00224bb0();
M2C_UNK enqueue_render_graph_record();
M2C_UNK retire_tcb_record();
extern u8 *D_0046FDFC;
extern f32 D_00470710;
extern s32 D_0058BAE0[];
extern M2C_UNK D_0058BB30[];
extern s8 D_0058BB36[];
extern s32 D_0058BB38[];
extern void FUN_00223660();

void FUN_00222a90(u8 *arg0)
{
  u8 **new_var4;
  u8 *new_var2;
  M2C_UNK *var_v1;
  f32 temp_f1;
  u8 *temp_a0;
  s8 *new_var3;
  u8 *temp_s0;
  u8 *temp_s0_2;
  u8 *temp_v1;
  u8 *new_var;
  var_v1 = D_0046FDFC;
  temp_s0 = arg0 + 0x30;
  temp_a0 = ((s8 *) arg0) + 0x30;
  FUN_00224680(temp_s0);
  arg0 = (s8 *) arg0;
  if ((*((s32 *) (((s8 *) var_v1) + 0xE30))) & 2)
  {
    var_v1 = &FUN_00223660;
    if ((&FUN_00223660) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    new_var3 = arg0 + 0x1C;
    *((M2C_UNK **) new_var3) = var_v1;
    return;
    return;
  }
  FUN_00224bb0(&(*D_0058BB30));
  FUN_002249b0();
  if ((*D_0058BB38) == 0)
  {
    if ((*D_0058BB36) != 0)
    {
      *((f32 *) (((s8 *) temp_s0) + 0x20)) = (f32) ((*((f32 *) (((s8 *) temp_s0) + 0x20))) + D_00470710);
    }
    else
    {
      *((f32 *) (((s8 *) temp_s0) + 0x20)) = 0.0f;
    }
    return;
  }
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x1C))) + D_00470710;
  *((f32 *) (((s8 *) temp_s0) + 0x1C)) = temp_f1;
  if (!(temp_f1 < 8.0f))
  {
    retire_tcb_record(*((u8 **) temp_a0));
    retire_tcb_record(arg0);
    *((s32 *) (((s8 *) var_v1) + 0xEF0)) = 0;
    arg0 = arg0 + 0x1C;
    temp_s0_2 = D_0046FDFC;
    *((s32 *) (((s8 *) temp_s0_2) + 0xE30)) = (s32) ((*((s32 *) (((s8 *) temp_s0_2) + 0xE30))) & (~1));
    enqueue_render_graph_record(*D_0058BAE0, 1);
    *D_0058BAE0 = 0;
    temp_v1 = *((u8 **) (((s8 *) temp_s0_2) + 0xEF0));
    if (temp_v1 != ((void *) 0))
    {
      temp_a0 = *(new_var4 = (u8 **) (((s8 *) temp_v1) + 0x30));
      new_var2 = (new_var = temp_s0_2);
      if (temp_a0 != ((void *) 0))
      {
        retire_tcb_record(temp_a0);
      }
      retire_tcb_record(*((u8 **) (((s8 *) new_var2) + 0xEF0)));
      *new_var4 = (void *) 0;
      *((u8 **) (((s8 *) new_var) + 0xEF0)) = (void *) 0;
    }
  }
}





