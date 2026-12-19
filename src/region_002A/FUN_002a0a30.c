#include "m2c_prelude.h"

extern u8 *D_004708CC;

void FUN_002a0a30(s32 arg0, s32 arg1, s32 arg2)
{
  s32 *new_var;
  new_var = (s32 *) ((*((s32 *) (((s8 *) D_004708CC) + 0x48))) + (arg0 * 4));
  *((s32 *) ((*new_var) + (arg1 << 5))) = arg2;
}

