#include "m2c_prelude.h"

extern s8 D_004703F4;
extern void *D_00470934;
extern void FUN_002d92c0();

void FUN_002d9510(void)
{
  f32 temp_f1;
  f32 var_f2;
  s8 *a;
  a = (s8 *) D_00470934;
  if (D_004703F4 != 3)
  {
    var_f2 = 1.0f;
  }
  else
  {
    var_f2 = 1.2f;
  }
  temp_f1 = (*((f32 *) (a + 0x394)) = (*((f32 *) (a + 0x394))) + var_f2);
  if (!(temp_f1 <= 60.0f))
  {
    *((s32 *) (a + 0x394)) = 0;
    *((void **) (a + 0x35C)) = &FUN_002d92c0;
  }
}

