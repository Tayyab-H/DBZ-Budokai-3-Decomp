#include "m2c_prelude.h"

extern s32 D_0047062C;
extern s32 D_0051C770[];

void unregister_callback_record_by_address(u8 *arg0)
{
  s32 var_a2;
  s32 *var_a1;
  s32 new_var;
  var_a2 = 0;
  var_a1 = D_0051C770;
  loop_1:
  new_var = *var_a1;
  if (new_var == (s32) arg0)
  {
    *((u8 **) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x28)))) + 0x24)) = (u8 *) (*((u8 **) (((s8 *) arg0) + 0x24)));
    *((u8 **) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x24)))) + 0x28)) = (u8 *) (*((u8 **) (((s8 *) arg0) + 0x28)));
    (&(*D_0051C770))[var_a2] = 0;
    D_0047062C -= 1;
    return;
  }

  var_a2 += 1;
  var_a1 += 1;
  if (var_a2 >= 0x100)
  {
    return;
  }
  goto loop_1;
}


