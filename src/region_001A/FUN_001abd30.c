#include "m2c_prelude.h"

M2C_UNK memset_001258f8();

void FUN_001abd30(void *arg0)
{
  s32 var_v0;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg0) + 0x1E4));
  if (temp_v0 != ((void *) 0))
  {
    var_v0 = *((s32 *) (((s8 *) temp_v0) + 8));
  }
  else
  {
    var_v0 = 0;
  }
  *((s32 *) (((s8 *) arg0) + 0x1E8)) = var_v0;
  *((s32 *) (((s8 *) arg0) + 0x1EC)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x1F0)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x1F4)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x3FC)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x400)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x3F8)) = 1;
  *((s32 *) (((s8 *) arg0) + 0x40C)) = 0;
  memset_001258f8(((s8 *) arg0) + 0x1F8, 0, 0x200);
}

