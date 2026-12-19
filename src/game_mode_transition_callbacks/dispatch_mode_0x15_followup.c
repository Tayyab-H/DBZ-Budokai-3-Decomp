#include "m2c_prelude.h"

M2C_UNK FUN_002b9790();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s32 D_00470600;
extern s16 D_00470608;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
void advance_mode_0x13_from_mode_0x15_handoff();

void dispatch_mode_0x15_followup(u8 *arg0)
{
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
    if (&advance_mode_0x13_from_mode_0x15_handoff == (void *) 0)
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &advance_mode_0x13_from_mode_0x15_handoff;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    switch (D_00470600)
    {
      case 19:
        *D_004B4BB0 = 1;
        FUN_002b9790(D_00470608, 0);
        return;

      case 5:
        initialize_game_mode_runtime(5, D_00470600);
        break;

    }

  }
}

