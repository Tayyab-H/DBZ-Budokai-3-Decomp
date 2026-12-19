#include "m2c_prelude.h"

M2C_UNK FUN_00298fc0();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s32 D_00470600;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void finish_mode_0x08_request();

void dispatch_mode_0x08_from_mode_0x0a_followup(u8 *arg0)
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
    if ((&finish_mode_0x08_request) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &finish_mode_0x08_request;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    switch (D_00470600)
    {
    case 8:
      *D_004B4BB0 = 1;
      FUN_00298fc0(D_00470600);
      break;
    }
  }
}


