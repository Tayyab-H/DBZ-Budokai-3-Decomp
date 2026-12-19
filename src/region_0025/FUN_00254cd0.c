#include "m2c_prelude.h"

typedef struct PanelState PanelState;
void FUN_002543b0(PanelState *);
M2C_UNK retire_tcb_record();
void set_render_record_value(s32 arg0, s32 arg1, f32 arg2);
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_animation_node();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern void *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_00470710;

void FUN_00254cd0(void *arg0)
{
  s32 temp_a0;
  s32 var_v1;
  s8 *new_var2;
  void *temp_s2;
  void *temp_s1;
  s8 *new_var;
  void *new_var3;
  new_var3 = D_0046FDFC;
  temp_s2 = ((u8 *) arg0) + 0x30;
  temp_s1 = ((u8 *) (*((s32 *) (((s8 *) arg0) + 0x30)))) + 0x30;
  if (D_00470570 != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v1 = 0;
  }
  new_var = (s8 *) temp_s2;
  if (var_v1 == 0)
  {
    *((f32 *) (new_var + 8)) = (f32) ((*((f32 *) (new_var + 8))) + D_00470710);
    temp_a0 = *((s32 *) (((s8 *) new_var3) + 0xE60));
    D_00470704 = temp_a0;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04000000, new_var3);
    D_00470238 = 0;
    D_00470238 = 0;
    set_render_record_value(*((s32 *) (((s8 *) temp_s1) + 4)), 1, *((f32 *) (new_var + 8)));
    FUN_002543b0((PanelState *)temp_s2);
    update_render_animation_node(*((s32 *) ((new_var2 = (s8 *) temp_s1) + 4)));
    if (!((*((f32 *) (new_var + 8))) <= 10.0f))
    {
      retire_tcb_record(arg0);
    }
  }
}




