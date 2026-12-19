#include "m2c_prelude.h"

M2C_UNK FUN_00269b90();
M2C_UNK FUN_00269cc0();
M2C_UNK FUN_00272a20();
extern f32 D_004703BC;
extern void *D_004707E0;
extern void FUN_0026a620();

void FUN_0026adc0(void *arg0)
{
  void *new_var2;
  float new_var;
  void (*var_v1)();
  float new_var3;
  *((s32 *) (((s8 *) D_004707E0) + 0x44)) = (*((s32 *) (((s8 *) D_004707E0) + 0x40)) = 0);
  *((s32 *) (((s8 *) D_004707E0) + 0x48)) = 0;
  new_var = 60.0f - (((f32) (*((s32 *) (((s8 *) arg0) + 0x30)))) * D_004703BC);
  new_var3 = 0.5f - (0.5f * (new_var / 60.0f));
  *((f32 *) (((s8 *) D_004707E0) + 0x4C)) = (f32) new_var3;
  FUN_00269b90(new_var2);
  FUN_00269cc0();
  *((s32 *) (((s8 *) arg0) + 0x30)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x30))) + 1);
  if (!((((f32) (*((s32 *) (((s8 *) arg0) + 0x30)))) * D_004703BC) < 60.0f))
  {
    new_var2 = D_004707E0;
    *((f32 *) (((s8 *) D_004707E0) + 0x4C)) = 0.5f;
    FUN_00272a20(0, 0, 0);
    var_v1 = &FUN_0026a620;
    if ((&FUN_0026a620) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((void (**)()) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}


