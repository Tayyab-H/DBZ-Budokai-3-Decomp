#include "m2c_prelude.h"

M2C_UNK FUN_0021c460();
#include "preview_panel_task.h"

void advance_render_animation_node(s32 a, f32 b);
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK retire_tcb_record();
M2C_UNK set_resource_translation_context();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern void *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_00470710;

void FUN_00258e80(void *arg0)
{
  s8 *new_var2;
  s32 temp_a0;
  s8 *new_var3;
  s32 var_v1;
  void *temp_s0;
  void *temp_s1;
  void *temp_s3;
  s8 *new_var;
  temp_s0 = ((u8 *) arg0) + 0x30;
  temp_s1 = D_0046FDFC;
  new_var = (s8 *) arg0;
  new_var2 = (s8 *) temp_s1;
  temp_s3 = ((u8 *) (*((s32 *) (new_var + 0x30)))) + 0x30;
  FUN_0021c460(*((s32 *) (new_var + 0x64)));
  if (D_00470570 != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v1 = 0;
  }
  new_var = new_var2;
  if (var_v1 == 0)
  {
    new_var3 = (s8 *) (((u8 *) arg0) + 0x30);
    *((f32 *) (new_var3 + 8)) = (f32) ((*((f32 *) (new_var3 + 8))) + D_00470710);
    temp_a0 = *((s32 *) (new_var + 0xE60));
    D_00470708 = 0;
    D_00470704 = temp_a0;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04000000);
    D_00470238 = (D_00470238 = 0);
    push_render_state_record(0);
    advance_render_animation_node(*((s32 *) (((s8 *) temp_s3) + 4)), 1.0f);
    pop_render_state_record();
    FUN_00258d40((PreviewState *)temp_s0, 0xF6);
    if (!((*((f32 *) (((s8 *) temp_s0) + 8))) < 30.0f))
    {
      retire_tcb_record(arg0);
    }
  }
}





