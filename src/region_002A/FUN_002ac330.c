#include "m2c_prelude.h"

M2C_UNK FUN_002ac190();

void FUN_002ac330(void *arg0, void *arg1)
{
  u8 *a3 = *((u8 **) (((u8 *) arg1) + 0x2C));
  u8 *a2 = (*((u8 **) (((u8 *) arg1) + 0x38))) + 0x70;
  s32 v1 = *((s32 *) (a3 + 8));
  if (v1 != 0)
  {
    *((s32 *) (((u8 *) arg0) + 0x3C)) = v1;
    *((s32 *) (a2 + 0)) = 0;
    *((s32 *) (a2 + 4)) = 0;
    *((f32 *) (a2 + 8)) = *((f32 *) (a3 + 4));
    *((f32 *) (a2 + 0xC)) = *((f32 *) (a3 + 0));
    *((void **) (((u8 *) arg0) + 0x10)) = FUN_002ac190;
    FUN_002ac190(arg0, arg1);
  }
  else
  {
    void *t = *((void **) ((a2 = (u16 *) arg0) + 0x10));
    if (t == FUN_002ac190)
    {
      *((void **) (((u8 *) arg0) + 0x10)) = (void *) 0;
    }
  }
  FUN_002ac190(arg0, arg1);
}

