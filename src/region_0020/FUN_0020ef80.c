#include "m2c_prelude.h"
extern void FUN_0020bbd0(void *);
extern u8 D_00568C90[];
void FUN_0020ef80(s32 arg0)
{
  int new_var;
  new_var = arg0 << 5;
  new_var = (new_var + arg0) << 2;
  FUN_0020bbd0((void *) (((u8 *) D_00568C90) + ((new_var + arg0) * 64)));
}

