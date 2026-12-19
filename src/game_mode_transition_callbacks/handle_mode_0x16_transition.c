#include "m2c_prelude.h"

M2C_UNK FUN_00267d60();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void dispatch_mode_0x16_followup();

void handle_mode_0x16_transition(u8 *arg0)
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
  if ((var_v1 == 0) && (D_00470600 != (-1)))
  {
    var_v1_2 = &dispatch_mode_0x16_followup;
    if ((&dispatch_mode_0x16_followup) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    switch (D_00470600) {
    case 5:
      FUN_00267d60(D_00470600);
      break;
    }
  }
}

