#include "m2c_prelude.h"

M2C_UNK FUN_0026b880();
M2C_UNK FUN_0026fda0();
M2C_UNK request_audio_resource_on_route();
void set_audio_route_gain(s32 a, f32 b);
M2C_UNK set_audio_route_state();
extern s32 D_00452ED0[];
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern f32 D_004E0618[];
extern void FUN_0026bd50();

void FUN_0026c7c0(u8 *arg0)
{
  s8 *new_var2;
  s8 *new_var;
  M2C_UNK *var_v1;
  s8 *new_var3;
  s32 temp_s2;
  u8 *temp_s0;
  temp_s0 = arg0 + 0x30;
  *((s32 *) (((s8 *) D_004707E0) + 0x40)) = 0;
  *((s32 *) (((s8 *) D_004707E0) + 0x44)) = 0;
  *((s32 *) (((s8 *) D_004707E0) + 0x48)) = 0;
  *((f32 *) (((s8 *) D_004707E0) + 0x4C)) = (f32) (0.5f * ((60.0f - (((f32) (*((s32 *) (((s8 *) arg0) + 0x30)))) * D_004703BC)) / 60.0f));
  FUN_0026b880(new_var);
  *((s32 *) (((s8 *) arg0) + 0x30)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x30))) + 1);
  if (!((((f32) (*((s32 *) (((s8 *) arg0) + 0x30)))) * D_004703BC) < 60.0f))
  {
    *((s32 *) (((s8 *) D_004707E0) + 0x15C)) = 0;
    *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = 4;
    new_var3 = (s8 *) D_004707E0;
    new_var = new_var3;
    *((s32 *) (new_var3 + 0x190)) = 4;
    *((s32 *) (new_var + 0x188)) = 0;
    temp_s2 = *D_00452ED0;
    set_audio_route_gain(1, D_004E0618[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, temp_s2 | 0x20000, 0);
    *((f32 *) (((s8 *) D_004707E0) + 0x4C)) = 0.0f;
    *((s32 *) (((s8 *) arg0) + 0x30)) = 0;
    *((s32 *) (((s8 *) temp_s0) + 8)) = (s32) (*((s32 *) (((s8 *) D_004707E0) + 0x50)));
    *((s32 *) (((s8 *) temp_s0) + 0xC)) = 4;
    FUN_0026fda0();
    var_v1 = &FUN_0026bd50;
    if ((&FUN_0026bd50) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    new_var = D_004707E0;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}





