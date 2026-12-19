#include "m2c_prelude.h"

s32 register_tcb();
extern void *D_004708BC;
extern void FUN_0029cc20();
extern char D_0046EA28[];

void FUN_0029cdb0(void)
{
  *((s32 *) (((s8 *) D_004708BC) + 0x10)) = register_tcb(&FUN_0029cc20, 0, 0x8000, 2, 0x10000, D_0046EA28);
}

