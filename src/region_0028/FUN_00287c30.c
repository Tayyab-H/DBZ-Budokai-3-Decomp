#include "m2c_prelude.h"

void FUN_00287c30(void *arg0, s32 arg1)
{
  int new_var;
  void *temp_a2;
  if (arg0 != ((void *) 0))
  {
    temp_a2 = *((void **) (((s8 *) arg0) + 0x30));
    *((u16 *) (((s8 *) temp_a2) + 0x240)) = (u16) ((*((u16 *) (((s8 *) temp_a2) + 0x240))) | ((0, new_var = arg1 & 0xFFFF)));
  }
}


