#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of dispatch_mode_0x04_followup (.L001EE9D0). */

M2C_UNK FUN_001b1090();
M2C_UNK FUN_002e21c0();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s32 D_00470600;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void advance_mode_0x04_handoff();

void dispatch_mode_0x04_followup(u8 *arg0)
{
  s32 new_var;
  M2C_UNK *var_v1_2;
  s32 var_v1;
  if ((*D_004B4BB1) != 0)
  {
    initialize_game_mode_runtime(*D_004B4BB2);
    var_v1 = 1;
  }
  else
  {
    var_v1 = 0;
  }
  if ((var_v1 == 0) && (D_004705FC != 0))
  {
    if ((&advance_mode_0x04_handoff) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &advance_mode_0x04_handoff;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    new_var = D_00470600;
    switch (new_var)
    {
      case 2:
        *D_004B4BB0 = 0;
        FUN_002e21c0(new_var);
        return;

      case 3:
        *D_004B4BB0 = 0;
        FUN_001b1090(new_var);
        break;

    }

  }
}

