#include "m2c_prelude.h"

M2C_UNK FUN_002bdf50();
extern void *D_0047011C;

void FUN_002be830(void *arg0)
{
  *((s16 *) (((s8 *) arg0) + 0x2A)) = 6;
  *((s16 *) (((s8 *) arg0) + 0x2C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x24)) = 0x400010;
  FUN_002bdf50((((s8 *) D_0047011C) + ((*((s32 *) (((s8 *) D_0047011C) + 0x1A8))) << 2)) + 0x160, arg0);
}


