#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of advance_mode_0x13_handoff (.L001EC240). */

M2C_UNK FUN_002b96f0();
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
extern void follow_mode_0x14_request();
extern void follow_mode_0x15_request();

void advance_mode_0x13_handoff(u8 *arg0)
{
  M2C_UNK *var_v0;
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
    D_004705FC = 0;
    *D_004B4B40 = (s8) temp_a1;
    D_00470604 = -1;
    D_00470600 = temp_a0;
    switch (*D_004B4B40)
    {
      case 5:
        var_v0 = &dispatch_game_mode_5_transition_callback;
        *D_004B4B41 = 0;
        if ((&dispatch_game_mode_5_transition_callback) == ((void *) 0))
        {
          var_v0 = (void *) 0;
        }
        *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v0;
        break;

      case 20:
        *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (&follow_mode_0x14_request == ((void *) 0)) ? (void *) 0 : &follow_mode_0x14_request;
        break;

      case 21:
        *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (&follow_mode_0x15_request == ((void *) 0)) ? (void *) 0 : &follow_mode_0x15_request;
        break;
    }

    FUN_002b96f0(temp_a0, temp_a1);
  }
}
