#include "m2c_prelude.h"

extern void *D_0047011C;

void FUN_002be7c0(void *arg0)
{
  s32 temp_a0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x14));
  switch (temp_a0)
  {
    case 0:
      *((s32 *) (((s8 *) D_0047011C) + 0x1BC)) = (s32) ((*((s32 *) (((s8 *) D_0047011C) + 0x1BC))) | 1);
      *((s32 *) (((s8 *) D_0047011C) + 0x1C0)) = 0;
      return;
      return;

    case 1:
      *((s32 *) (((s8 *) D_0047011C) + 0x1BC)) = (s32) ((*((s32 *) (((s8 *) D_0047011C) + 0x1BC))) & (~1));
      *((s32 *) (((s8 *) D_0047011C) + 0x1C0)) = 0;

  }

}

