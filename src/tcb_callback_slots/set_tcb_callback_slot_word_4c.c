#include "m2c_prelude.h"

extern s32 D_004704D4;

void set_tcb_callback_slot_word_4c(s32 arg0, s32 arg1)
{
  int new_var3[2];
  new_var3[1] = D_004704D4;
  new_var3[0] = arg0 * 0x5C;
  if (((!arg1) && (!arg1)) && (!arg1))
  {
  }
  *((s32 *) (((s8 *) (new_var3[0] + new_var3[1])) + 0x4c)) = arg1;
}


