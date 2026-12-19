#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of advance_game_mode_transition_callback (.L001EAD00). */

M2C_UNK empty_game_mode_transition_hook();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705F8;
extern s32 D_004705FC;
extern s32 D_00470600;
extern s32 D_00470604;
extern s8 D_004B4B40[];
extern s8 D_004B4B41[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void dispatch_game_mode_5_transition_callback();
extern void dispatch_scene_mode_0x18_transition_callback();

void advance_game_mode_transition_callback(u8 *arg0)
{
  M2C_UNK *var_v0;
  M2C_UNK *var_v0_2;
  s32 temp_a0;
  s32 temp_a1;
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
  if ((var_v1 == 0) && (D_004705F8 != 0))
  {
    temp_a1 = D_00470600;
    temp_a0 = D_00470604;
    D_004705F8 = 0;
    D_004705FC = 0;
    *D_004B4B40 = (s8) temp_a1;
    D_00470604 = -1;
    D_00470600 = temp_a0;
    switch (*D_004B4B40)
    {
      case 24:
        if ((&dispatch_scene_mode_0x18_transition_callback) == ((void *) 0))
        {
          var_v0 = (void *) 0;
        }
        else
        {
          var_v0 = &dispatch_scene_mode_0x18_transition_callback;
        }
        *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v0;
        break;

      case 5:
        var_v0_2 = &dispatch_game_mode_5_transition_callback;
        *D_004B4B41 = 0;
        if ((&dispatch_game_mode_5_transition_callback) == ((void *) 0))
      {
        var_v0_2 = (void *) 0;
      }
        *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v0_2;
        break;

    }

    empty_game_mode_transition_hook(temp_a0, temp_a1);
  }
}
