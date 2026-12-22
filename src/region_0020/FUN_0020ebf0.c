#include "m2c_prelude.h"

/* FUN_0020b600(slot) takes the effect slot, but retail calls it right after FUN_0020bdb0(slot)
   without setting $a0 again: that leaf leaves the slot in $a0. The call below reproduces this;
   the declaration is left without a prototype so it claims nothing about the parameter. */
void FUN_0020b600();
M2C_UNK FUN_0020bdb0();
extern void *D_00470570;
extern u8 D_00568C90[];

void FUN_0020ebf0(s32 arg0)
{
  void *temp_a0;
  int new_var;
  if ((*((s8 *) (((s8 *) D_00470570) + 0x8975))) != 1)
  {
    new_var = (arg0 * 0x21) * 4;
    temp_a0 = D_00568C90 + ((new_var + arg0) * 0x40);
    if (((*((s32 *) (((s8 *) temp_a0) + 0x94))) != 0) && ((*((s32 *) (((s8 *) temp_a0) + 0x9C))) != 0))
    {
      FUN_0020bdb0(temp_a0, arg0 * 0x84);
      FUN_0020b600();
    }
  }
}

