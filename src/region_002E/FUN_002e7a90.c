#include "m2c_prelude.h"

void FUN_002e6fa0(void *a, f32 b);
extern f32 D_004703BC;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void FUN_002e7a00();

void FUN_002e7a90(u8 *arg0)
{
  u8 *s0 = arg0 + 0x30;
  f32 t;
  void *fp;
  FUN_002e6fa0(s0, 1.0f);
  if (((*D_00492FCE) | (*D_00493086)) & 8)
  {
    *((f32 *) (s0 + 4)) = D_004703BC;
  }
  t = (*((f32 *) (s0 + 4))) - D_004703BC;
  *((f32 *) (s0 + 4)) = t;
  if (t < 0.0f)
  {
    *((f32 *) (s0 + 4)) = 50.0f;
    if (FUN_002e7a00 == 0U)
    {
      fp = 0;
    }
    else
    {
      fp = (void *) FUN_002e7a00;
    }
    *((void **) (arg0 + 0x1C)) = fp;
  }
}


