#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

M2C_UNK FUN_00284aa0();
void FUN_002861b0(void *);
s32 acquire_render_record_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern M2C_UNK D_0046B860[];
extern M2C_UNK D_0046B861[];
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void FUN_002872a0(tcb_record *);

void FUN_002878b0(tcb_record *record)
{
    u8 *arg0 = (u8 *)record;
  M2C_UNK *var_v1;
  f32 temp_f1;
  s32 temp_a0_3;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s8 *new_var;
  s32 temp_a0_6;
  u8 temp_a2;
  u8 *temp_s0;
  s8 *new_var2;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  FUN_00284aa0(temp_s0);
  FUN_002861b0(temp_s0);
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x28C))) - D_004703BC;
  *((f32 *) (((s8 *) temp_s0) + 0x28C)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    new_var2 = (s8 *) temp_s0;
    temp_a2 = *((u8 *) (new_var2 + 0x260));
    *((s16 *) (((s8 *) (*((u8 **) (new_var2 + 0x230)))) + 0x34)) = *((s16 *) &((struct { u8 bytes[12]; } *) (temp_s0 + 0x4C))[temp_a2]);
    *((s8 *) (new_var2 + 0x263)) = 0;
    *((s8 *) (new_var2 + 0x262)) = 2;
    *((s8 *) (new_var2 + 0x264)) = 2;
    temp_a0 = *((s32 *) (new_var2 + 4));
    D_00470704 = temp_a0;
    D_0047070C = 0x7000;
    D_00470708 = 0;
    new_var = new_var2;
    set_resource_translation_context(temp_a0, 0x7000, temp_a2);
    D_00470238 = 0;
    temp_a0_2 = *((s32 *) (new_var2 + 0x3C));
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
    }
    *((s32 *) (new_var + 0x3C)) = acquire_render_record_node((*((s32 **)(*((u8 **)(new_var + 0)) + 0x1C)))[0x68 / 4], 0.0f);
    temp_a0_3 = *((s16 *) (new_var2 + 0x25C));
    if ((*((s16 *) (new_var2 + 0x25E))) != temp_a0_3)
    {
      *((s16 *) (new_var + 0x25E)) = temp_a0_3;
      temp_a0_4 = *((s32 *) (new_var + 4));
      D_00470704 = temp_a0_4;
      D_0047070C = 0x7000;
      D_00470708 = 0;
      set_resource_translation_context(temp_a0_4, 0x7000);
      D_00470238 = 0;
      temp_a0_5 = *((s32 *) (new_var + 0x18));
      if (temp_a0_5 != 0)
      {
        collect_render_node_graph(temp_a0_5, 1);
      }
      temp_a2 = ((u8 *)D_0046B860)[*((s16 *)(new_var2 + 0x25C)) * 2];
      *((s32 *) (new_var + 0x18)) = acquire_render_record_node((*((s32 **)(*((u8 **)(new_var2 + 0)) + 0x1C)))[temp_a2], 0.0f);
      temp_a0_6 = *((s32 *) (new_var + 0x28));
      if (temp_a0_6 != 0)
      {
        collect_render_node_graph(temp_a0_6, 1);
      }
      temp_s0 = (u8 *)D_0046B861 + *((s16 *)(new_var + 0x25C)) * 2;
      *((s32 *) (new_var + 0x28)) = acquire_render_record_node((*((s32 **)(*((u8 **)(new_var + 0)) + 0x1C)))[*temp_s0], 0.0f);
    }
    *(s32 *)(arg0 + 0x1C) = (FUN_002872a0 == 0) ? 0 : (s32)(u32)FUN_002872a0;
  }
}






