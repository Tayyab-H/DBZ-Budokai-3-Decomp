#include "m2c_prelude.h"

s32 FUN_001a2010();
extern u32 D_00470838;
extern s32 D_0047084C;
extern void FUN_00289be0();

void FUN_00289df0(u8 *arg0)
{
  M2C_UNK *var_v1;
  if (((u32 *) &D_00470838)[D_0047084C] & 0x8000)
  {
    D_0047084C ^= 1;
    return;
  }
  if (FUN_001a2010(D_0047084C, 0, 0) != 0)
  {
    D_0047084C ^= 1;
    return;
  }
  if (&FUN_00289be0 == (void *) 0)
  {
    var_v1 = (void *) 0;
  }
  else
  {
    var_v1 = &FUN_00289be0;
  }
  *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
}
