#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
extern s32 D_005AA5A0[];
extern s32 D_0046BB70[];
extern void FUN_00298770();

void FUN_00298fc0(void)
{
  *D_005AA5A0 = register_tcb(FUN_00298770, 0, 0x9000, 2, 0x20000, D_0046BB70);
}
