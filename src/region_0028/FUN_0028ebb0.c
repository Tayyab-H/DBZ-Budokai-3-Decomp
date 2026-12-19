#include "m2c_prelude.h"

void FUN_0028ebb0(void *arg0, s32 arg1, void *arg2, s32 arg3)
{
  s32 new_var;
  s32 new_var2;
  new_var = *((s32 *) (((s8 *) (*((void **) (((s8 *) ((s32 *) (*((s32 *) (((s8 *) arg2) + 0x1C))))[arg3]) + 4)))) + 0x1C));
  *((u16 *) (((s8 *) arg0) + 0x30)) = (u16) (((*((u16 *) (((s8 *) arg0) + 0x30))) & (~1)) | (new_var2 = arg1));
  *((s32 *) (((s8 *) arg0) + 0x44)) = (s32) new_var;
}

