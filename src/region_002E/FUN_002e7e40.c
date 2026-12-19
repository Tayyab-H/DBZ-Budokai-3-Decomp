#include "m2c_prelude.h"

void FUN_002e72c0(void *a, f32 b);
extern f32 D_004703BC;
extern void FUN_002e7d60();

void FUN_002e7e40(void *arg0)
{
  u8 *s0 = (u8 *)arg0 + 0x30;
  f32 t;
  void *fp;
  f32 temp_f1 = *((f32 *)(((s8 *)arg0) + 0x34));
  FUN_002e72c0(s0, temp_f1 / 50.0f);
  t = *((f32 *)(s0 + 4)) - D_004703BC;
  *((f32 *)(s0 + 4)) = t;
  if (t < 0.0f)
  {
    *((f32 *)(s0 + 4)) = 50.0f;
    if (FUN_002e7d60 == 0U)
    {
      fp = 0;
    }
    else
    {
      fp = (void *)FUN_002e7d60;
    }
    *((void **)(((s8 *)arg0) + 0x1C)) = fp;
  }
}
