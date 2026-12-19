#include "m2c_prelude.h"

M2C_UNK FUN_00299000();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void dispatch_mode_0x08_from_mode_0x0a_followup();

void follow_mode_0x0a_request(u8 *arg0)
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
    var_v1_2 = &dispatch_mode_0x08_from_mode_0x0a_followup;
    if ((&dispatch_mode_0x08_from_mode_0x0a_followup) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    switch (D_00470600) {
    case 8:
      FUN_00299000(D_00470600);
      break;
    }
  }
}

