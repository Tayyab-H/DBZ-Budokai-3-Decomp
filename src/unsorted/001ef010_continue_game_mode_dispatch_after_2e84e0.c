#include "m2c_prelude.h"

M2C_UNK FUN_002e84e0();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void continue_game_mode_dispatch_after_2e8470();

void continue_game_mode_dispatch_after_2e84e0(u8 *arg0)
{
  s32 new_var;
  M2C_UNK *var_v0;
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
  if ((var_v1 == 0) && ((new_var = D_00470600) != -1))
  {
    var_v0 = (&continue_game_mode_dispatch_after_2e8470 == (void *)0) ? (void *)0 : &continue_game_mode_dispatch_after_2e8470;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v0;
    FUN_002e84e0(new_var);
  }
}

