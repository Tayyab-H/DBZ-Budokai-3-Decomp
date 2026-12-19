#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of dispatch_mode_0x06_followup (.L001EE238). */

M2C_UNK FUN_00267c40();
M2C_UNK FUN_00298fc0();
M2C_UNK FUN_002ec710();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s32 D_00470600;
extern s32 D_00470608;
extern s8 D_004B4B62[];
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern s8 D_004B4BE9[];
extern void advance_mode_0x06_handoff();

void dispatch_mode_0x06_followup(u8 *arg0)
{
  M2C_UNK *var_v1_2;
  unsigned long new_var;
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
    if ((&advance_mode_0x06_handoff) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &advance_mode_0x06_handoff;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    switch (D_00470600)
    {
      case 5:
        *D_004B4BB0 = 0;
        FUN_00267c40(*D_004B4B62, *D_004B4BE9);
        return;

      case 7:
        *D_004B4BB0 = 1;
        FUN_002ec710(D_00470608);
        return;

      case 8:
        *D_004B4BB0 = 1;
        FUN_00298fc0(D_00470600);
        break;

    }

  }
}

