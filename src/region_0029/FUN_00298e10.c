#include "m2c_prelude.h"

extern struct { void *ptr; char padding[8]; } D_005AA604;

void FUN_00298e10(int arg0)
{
  s8 *new_var;
  new_var = (s8 *) D_005AA604.ptr;
  *((s32 *) (new_var + 0x11D4)) = arg0;
  *((s32 *) (new_var + 0x11D8)) = arg0;
}


