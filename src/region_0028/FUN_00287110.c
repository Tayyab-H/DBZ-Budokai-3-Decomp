#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

M2C_UNK FUN_00284aa0();
M2C_UNK FUN_00285ef0();
void FUN_002861b0(void *);
s32 acquire_render_record_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern u8 D_0046B860[];
extern u8 D_0046B861[];
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void FUN_002872a0(tcb_record *);

void FUN_00287110(tcb_record *record)
{
    u8 *arg0 = (u8 *)record;
  StageMenuTick var_v1;
  s8 *new_var;
  f32 temp_f1;
  s16 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  u8 *temp_s0;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  *((s32 *) (((s8 *) temp_s0) + 0x26C)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0x26C))) + (*((s32 *) (((s8 *) temp_s0) + 0x274))));
  *((s32 *) (((s8 *) temp_s0) + 0x26C)) = (s32) ((u16) (*((s32 *) (((s8 *) temp_s0) + 0x26C))));
  FUN_00284aa0(temp_s0);
  FUN_002861b0(temp_s0);
  FUN_00285ef0(temp_s0);
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x27C))) - D_004703BC;
  *((f32 *) (((s8 *) temp_s0) + 0x27C)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0x230)))) + 0x34)) = (s16) (*((s16 *) (((s8 *) temp_s0) + 0x25C)));
    new_var = (s8 *) temp_s0;
    *((s8 *) (new_var + 0x263)) = 0;
    temp_a0 = *((s16 *) (new_var + 0x25C));
    if ((*((s16 *) (new_var + 0x25E))) != temp_a0)
    {
      *((s16 *) (new_var + 0x25E)) = temp_a0;
      temp_a0_2 = *((s32 *) (new_var + 4));
      D_00470704 = temp_a0_2;
      D_0047070C = 0x7000;
      D_00470708 = 0;
      set_resource_translation_context(temp_a0_2, 0x7000);
      D_00470238 = 0;
      temp_a0_3 = *((s32 *) (new_var + 0x18));
      if (temp_a0_3 != 0)
      {
        var_v1 = (void *) 0;
        collect_render_node_graph(temp_a0_3, 1);
      }
      *((s32 *) (new_var + 0x18)) = acquire_render_record_node(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0)))) + 0x1C))) + (D_0046B860[(*((s16 *) (new_var + 0x25C))) * 2] * 4))), 0.0f);
      temp_a0_4 = *((s32 *) (new_var + 0x28));
      if (temp_a0_4 != 0)
      {
        collect_render_node_graph(temp_a0_4, 1);
      }
      *((s32 *) (new_var + 0x28)) = acquire_render_record_node(*((s32 *) ((*((u32 *) (((s8 *) (*((u8 **) (new_var + 0)))) + 0x1C))) + (D_0046B861[(*((s16 *) (new_var + 0x25C))) * 2] * 4))), 0.0f);
    }
    var_v1 = &FUN_002872a0;
    *((s32 *) (new_var + 0x26C)) = (s32) (*((s32 *) (new_var + 0x270)));
    *((s8 *) (new_var + 0x262)) = 2;
    *((s8 *) (new_var + 0x264)) = 2;
    *(s32 *)(arg0 + 0x1C) = (&FUN_002872a0 == 0) ? 0 : (s32)(u32)&FUN_002872a0;
  }
}






