#include "m2c_prelude.h"

s32 *register_tcb(void *, s32, s32, s32, s32, void *);
extern void *D_0046FE4C;
extern void FUN_0025d980();
extern s32 D_0046B080[];

s32 FUN_0025da10(void *arg0, void *arg1)
{
  s32 temp_s0;
  temp_s0 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  if ((*((s16 *) (((s8 *) D_0046FE4C) + 0x916))) == 0)
  {
    register_tcb(&FUN_0025d980, 0, 0x3900, 0x400, 0x800002, D_0046B080)[12] = temp_s0;
  }
  return 1;
}
