#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
extern char D_0046EAA8[];
extern void *D_004708D0;
extern void FUN_002a7160();

void FUN_002a8f00(void)
{
  void *temp_s0;
  temp_s0 = D_004708D0;
  if (temp_s0 != ((void *) 0))
  {
    *((s32 *) (((s8 *) temp_s0) + 0xC)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0xC))) | 1);
    if ((*((s32 *) (((s8 *) temp_s0) + 0x124))) >= 0)
    {
      *((s32 *) (((s8 *) temp_s0) + 0x128)) = register_tcb(&FUN_002a7160, 0, 0x8000, 0x4000, 0, D_0046EAA8);
      *((s32 *) (((s8 *) temp_s0) + 0x12C)) = 0;
    }
  }
}

