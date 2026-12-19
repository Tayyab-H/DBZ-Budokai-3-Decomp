#include "m2c_prelude.h"

extern u8 *D_005AA604 __attribute__((section(".data")));
extern s32 D_005AA644[1] __attribute__((section(".data")));

void FUN_00298990(s32 arg0, s32 arg1, u32 arg2)
{
  s8 *new_var;
  if ((arg0 == (*((s8 *) (((s8 *) D_005AA604) + 0x11E1)))) && (arg1 == (*((s8 *) (((s8 *) D_005AA604) + 0x11E2)))))
  {
    if (arg2 != (*((s8 *) (((s8 *) D_005AA604) + 0x11E3))))
    {
      goto block_4;
    }
  }
  else
  {
    block_4:
    *D_005AA644 |= 2;

    new_var = (s8 *) D_005AA604;
    *((s8 *) (new_var + 0x11E1)) = arg0;
    *((s8 *) (new_var + 0x11E2)) = arg1;
    *((s8 *) (new_var + 0x11E3)) = arg2;
  }
}



