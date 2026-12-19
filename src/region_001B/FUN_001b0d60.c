#include "m2c_prelude.h"

M2C_UNK FUN_001a8850();
M2C_UNK FUN_001ac240();
void FUN_001af100(s32 resume);
M2C_UNK FUN_001e9d80();
M2C_UNK FUN_00215c10();
M2C_UNK FUN_00219880();
M2C_UNK FUN_0021c6e0();
M2C_UNK FUN_002cc520();
M2C_UNK dispatch_character_action_callback();
M2C_UNK rebuild_background_render_tasks();
void restart_lighting_main_task(void);
M2C_UNK teardown_character_render_records_and_reinitialize();
M2C_UNK thunk_FUN_002361f0_001e9930();
extern M2C_UNK D_004682E0[];
extern u8 *D_00470570;

void FUN_001b0d60(void)
{
  u8 *new_var;
  dispatch_character_action_callback(3, 0);
  dispatch_character_action_callback(4, 0);
  FUN_001af100(1);
  new_var = D_00470570;
  *((s32 *) (((s8 *) new_var) + 0x8920)) = 0x3F800000;
  *((s32 *) (((s8 *) new_var) + 0x8924)) = 0x3CCCCCCD;
  FUN_001ac240(new_var);
  teardown_character_render_records_and_reinitialize();
  FUN_001a8850();
  restart_lighting_main_task();
  rebuild_background_render_tasks();
  FUN_0021c6e0();
  FUN_00215c10();
  FUN_001e9d80();
  FUN_00219880();
  thunk_FUN_002361f0_001e9930();
  FUN_002cc520();
  ((void (**)(void)) (&(*D_004682E0)))[(s32) (*((s32 *) (((s8 *) D_00470570) + 0x88F8)))]();
}
