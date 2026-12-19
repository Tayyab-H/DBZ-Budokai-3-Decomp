#include "m2c_prelude.h"

M2C_UNK FUN_00264ee0();
M2C_UNK FUN_00269820();
M2C_UNK FUN_0026e330();
M2C_UNK FUN_0029cdb0();
M2C_UNK FUN_002b9790();
M2C_UNK FUN_002c4010();
M2C_UNK FUN_002e1870();
M2C_UNK begin_scene_effect_resource_sequence();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s32 D_00470600;
extern s16 D_00470608;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void advance_game_mode_runtime_handoff();

void dispatch_game_mode_5_followup_callback(u8 *arg0)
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
    var_v1_2 = (&advance_game_mode_runtime_handoff == (void *)0) ? (void *)0 : &advance_game_mode_runtime_handoff;
    *(void **)(arg0 + 0x1C) = var_v1_2;
    switch (var_v1 = D_00470600)
    {
      case 6:
        *D_004B4BB0 = 1;
        FUN_0029cdb0(var_v1);
        break;

      case 16:
        *D_004B4BB0 = 1;
        FUN_002c4010(var_v1);
        break;

      case 19:
        *D_004B4BB0 = 1;
        FUN_002b9790(D_00470608, 0);
        break;

      case 28:
        *D_004B4BB0 = 0;
        FUN_002e1870(var_v1);
        break;

      case 22:
        *D_004B4BB0 = 1;
        FUN_0026e330(var_v1);
        break;

      case 4:
        *D_004B4BB0 = 0;
        FUN_00264ee0(D_00470608);
        break;

      case 14:
        *D_004B4BB0 = 1;
        FUN_00269820(D_00470608, 0);
        break;

      case 23:
        *D_004B4BB0 = 1;
        begin_scene_effect_resource_sequence((s8) D_00470608);
        break;

    }

  }
}

