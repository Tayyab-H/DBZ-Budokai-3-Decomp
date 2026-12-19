#include "m2c_prelude.h"

M2C_UNK FUN_002e70e0(void *arg0, f32 arg1);
extern f32 D_004703BC;
extern void FUN_002e7b40();

void FUN_002e7c20(void *arg0)
{
  u8 *s0;
  f32 t;
  void *fp;
  s0 = (u8 *) arg0 + 0x30;
  FUN_002e70e0(s0, *((f32 *) ((u8 *) arg0 + 0x34)) / 50.0f);
  t = *((f32 *) (s0 + 4)) - D_004703BC;
  *((f32 *) (s0 + 4)) = t;
  if (t < 0.0f)
  {
    *((f32 *) (s0 + 4)) = 50.0f;
    if (FUN_002e7b40 == 0U)
    {
      fp = 0;
    }
    else
    {
      fp = (void *) FUN_002e7b40;
    }
    *((void **) ((u8 *) arg0 + 0x1C)) = fp;
  }
}
