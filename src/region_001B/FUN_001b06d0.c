#include "m2c_prelude.h"

extern void *D_00470570;

s32 FUN_001b06d0(void)
{
  if (D_00470570 == ((void *) 0))
  {
    return 0;
  }
  *((s32 *) (((s8 *) D_00470570) + 0x8914)) = 0;
  return 0;
}
