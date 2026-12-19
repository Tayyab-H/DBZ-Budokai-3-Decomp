#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of dispatch_scene_mode_0x18_followup_callback (.L001EB598). */

M2C_UNK FUN_001b1090();
M2C_UNK begin_scene_effect_resource_sequence();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s32 D_00470600;
extern s8 D_00470608;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void advance_scene_mode_runtime_handoff();

void dispatch_scene_mode_0x18_followup_callback(u8 *arg0)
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
    if ((&advance_scene_mode_runtime_handoff) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &advance_scene_mode_runtime_handoff;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    switch (D_00470600)
    {
      case 23:
        *D_004B4BB0 = 1;
        begin_scene_effect_resource_sequence(D_00470608);
        return;

      case 25:
        *D_004B4BB0 = 1;
        FUN_001b1090(D_00470600);
        break;

    }

  }
}

