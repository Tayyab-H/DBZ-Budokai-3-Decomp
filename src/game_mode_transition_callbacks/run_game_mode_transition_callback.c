#include "m2c_prelude.h"

M2C_UNK prepare_then_dispatch_scene_runtime_mode();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s32 D_00470600;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void advance_game_mode_transition_callback();

void run_game_mode_transition_callback(u8 *arg0)
{
  M2C_UNK *var_v1_2;
  u32 var_v1;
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
    if ((&advance_game_mode_transition_callback) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &advance_game_mode_transition_callback;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    switch (D_00470600)
    {
      case 24:
        *D_004B4BB0 = 1;
        prepare_then_dispatch_scene_runtime_mode(5, D_00470600);
        return;

      case 5:
        initialize_game_mode_runtime(5, D_00470600);
        break;

    }

  }
}
