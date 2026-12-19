#include "m2c_prelude.h"

M2C_UNK FUN_002b7690();
M2C_UNK FUN_002c0490();
M2C_UNK flush_render_queue_records();
s32 request_audio_resource_on_route();
void set_audio_route_gain(s32 handle, f32 gain);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_0047090C;
extern f32 D_004E0618[4];
extern void FUN_002b8d20();

void FUN_002b91f0(void *arg0)
{
  M2C_UNK *var_v1;
  s8 *new_var2;
  s8 *new_var;
  f32 temp_f1;
  s32 temp_a0;
  void *temp_s1;
  temp_s1 = *((void **) (((s8 *) arg0) + 0x30));
  temp_a0 = *((s32 *) (((s8 *) D_0047090C) + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  FUN_002b7690(temp_s1);
  flush_render_queue_records();
  temp_f1 = (*((f32 *) (((s8 *) temp_s1) + 0x68))) - D_004703BC;
  *((f32 *) (((s8 *) temp_s1) + 0x68)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    new_var2 = (s8 *) temp_s1;
    *((s8 *) (new_var2 + 0x5D)) = 2;
    *((s8 *) (new_var2 + 0x61)) = 3;
    FUN_002c0490(*((s32 *) (new_var2 + 0x54)), 0);
    *((s32 *) (new_var2 + 0x58)) = request_audio_resource_on_route(1, 0x21114, 0);
    ;
    set_audio_route_gain(*((s32 *) ((new_var = new_var2) + 0x58)), D_004E0618[0]);
    set_audio_route_state(*((s32 *) (new_var2 + 0x58)), 0);
    var_v1 = (M2C_UNK *) (&FUN_002b8d20);
    *((s8 *) (new_var2 + 0x5C)) = 0;
    if ((&FUN_002b8d20) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}


