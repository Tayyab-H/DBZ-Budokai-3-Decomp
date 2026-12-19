#include "m2c_prelude.h"

M2C_UNK FUN_0029cdf0();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void dispatch_mode_0x06_from_mode_0x0d_followup();

void follow_mode_0x0d_request(u8 *arg0)
{
  M2C_UNK *var_v0;
  s32 var_v1;
  s32 pending;
  if ((*D_004B4BB1) != 0)
  {
    initialize_game_mode_runtime(*D_004B4BB2);
    var_v1 = 1;
  }
  else
  {
    var_v1 = 0;
  }
  if ((var_v1 == 0) && ((pending = D_00470600) != -1))
  {
    var_v0 = (&dispatch_mode_0x06_from_mode_0x0d_followup == (void *)0) ? (void *)0 : &dispatch_mode_0x06_from_mode_0x0d_followup;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v0;
    FUN_0029cdf0(pending);
  }
}

