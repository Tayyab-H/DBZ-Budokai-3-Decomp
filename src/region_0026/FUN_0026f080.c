#include "m2c_prelude.h"

M2C_UNK FUN_003105b0();
M2C_UNK memset_001258f8();
s32 register_tcb(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern void *D_004707F4;
extern char D_0046B480[];
extern void FUN_0026ef00();

void FUN_0026f080(void)
{
  *((s32 *) (((s8 *) D_004707F4) + 0x10)) = register_tcb(&FUN_0026ef00, 0, 0x3000, 0x200, 2, D_0046B480);
  memset_001258f8((*((s32 *) (((s8 *) D_004707F4) + 0x10))) + 0x30, 0, 0x1C);
  FUN_003105b0();
}

