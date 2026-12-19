#include "m2c_prelude.h"

void FUN_002e70e0(u8 *a, f32 b);
extern f32 D_004703BC;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void FUN_002e7c20();

void FUN_002e7cb0(u8 *arg0)
{
  void (**new_var)();
  void (*var_v1)();
  f32 temp_f1;
  u8 *temp_s0;
  temp_s0 = arg0 + 0x30;
  FUN_002e70e0(temp_s0, 1.0f);
  if ((D_00492FCE[0] | D_00493086[0]) & 8)
  {
    *((f32 *) (temp_s0 + 4)) = D_004703BC;
  }
  temp_f1 = (*((f32 *) (temp_s0 + 4))) - D_004703BC;
  *((f32 *) (temp_s0 + 4)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((f32 *) (temp_s0 + 4)) = 50.0f;
    if (FUN_002e7c20 == 0U)
    {
      var_v1 = 0;
    }
    else
    {
      var_v1 = (void (*)()) FUN_002e7c20;
    }
    *((void **) (arg0 + 0x1C)) = (void *) var_v1;
  }
}

