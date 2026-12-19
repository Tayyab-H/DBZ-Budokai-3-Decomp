#include "m2c_prelude.h"

s32 register_tcb();
M2C_UNK release_file_request();
extern void *D_00470938;
extern void advance_scene_transition_overlay_to_input_phase();
extern u8 D_0046F3E0[];

void FUN_002e0c90(void)
{
  short new_var;
  void *temp_s0;
  temp_s0 = D_00470938;
  *((s32 *) (((s8 *) temp_s0) + 4)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0)))) + 0x54)));
  *((s32 *) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0)))) + 0x54)) = 0;
  release_file_request(*((void **) (((s8 *) temp_s0) + 0)), 0);
  new_var = 0;
  *((s32 *) (((s8 *) temp_s0) + new_var)) = new_var;
  *((s8 *) (((s8 *) temp_s0) + 0x14)) = 1;
  *((s32 *) (((s8 *) temp_s0) + 8)) = 3;
  *((s32 *) (((s8 *) temp_s0) + 0x18)) = register_tcb(&advance_scene_transition_overlay_to_input_phase, 0, 0x5000, 0x4000, 2, D_0046F3E0);
}


