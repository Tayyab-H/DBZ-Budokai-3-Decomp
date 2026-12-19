#include "m2c_prelude.h"

M2C_UNK FUN_001f0810();
M2C_UNK FUN_00291bf0();
M2C_UNK begin_fade_decrement();
s32 is_hyper_control_transition_pending();
extern M2C_UNK D_002935F0[];
extern s32 D_005AA640[];
extern void FUN_00295300();

void advance_hyper_control_mode_two_transition(u8 *arg0)
{
  M2C_UNK *var_v1;
  M2C_UNK *var_v1_2;
  FUN_00291bf0();
  if (is_hyper_control_transition_pending() == 0)
  {
    switch (*D_005AA640)
    {
    case 6:
      FUN_001f0810(0xA, 0);
      var_v1_2 = &(*D_002935F0);
      if ((&(*D_002935F0)) == ((void *) 0))
      {
        var_v1_2 = (void *) 0;
      }
      *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
      break;
    default:
      begin_fade_decrement(-1, 0);
      var_v1 = &FUN_00295300;
      if ((&FUN_00295300) == ((void *) 0))
      {
        var_v1 = (void *) 0;
      }
      *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
    }
  }
}

