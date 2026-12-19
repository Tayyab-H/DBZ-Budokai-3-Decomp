#include "m2c_prelude.h"

void FUN_002e0e50(s32, s32);
void initialize_game_mode_runtime(s32);
extern s32 D_004705F8;
extern s32 D_004705FC;
extern volatile s32 D_00470600;
extern volatile s32 D_00470604;
extern s8 D_004B4B40[];
extern s8 D_004B4B41[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
typedef void (*Callback)(u8 *);
extern void dispatch_game_mode_5_transition_callback(u8 *);

void advance_mode_0x1c_handoff(u8 *arg0)
{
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
    *D_004B4B41 = 0;
    D_004705F8 = 0;
    D_004705FC = 0;
    *D_004B4B40 = (s8) temp_a1;
    D_00470600 = temp_a0;
    D_00470604 = -1;
    *(Callback *)(arg0 + 0x1C) =
      dispatch_game_mode_5_transition_callback == 0 ? (Callback)0 : dispatch_game_mode_5_transition_callback;
    FUN_002e0e50(temp_a0, temp_a1);
  }
}
