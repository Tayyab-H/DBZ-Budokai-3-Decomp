#include "m2c_prelude.h"

void FUN_0028ec10(void *arg0, void *arg1, s32 arg2, s32 arg3)
{
  s32 *tbl = *((s32 **) (((u8 *) arg1) + 0x1C));
  s32 *entry = *((s32 **) (((u8 *) tbl) + (arg2 * 4)));
  int new_var;
  *((s32 *) (((s8 *) arg0) + 0x40)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) entry) + 8)))) + 0x14)));
  *((u16 *) (((s8 *) arg0) + 0x30)) = (u16) (new_var = ((*((u16 *) (((s8 *) arg0) + 0x30))) & (~2)) | (arg3 & 2));
}

