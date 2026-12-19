#include "m2c_prelude.h"
M2C_UNK FUN_00226030();
M2C_UNK evaluate_character_animation_condition();
M2C_UNK register_character_meta_control_transition();
void FUN_001e20f0(void *arg0)
{
  volatile unsigned int sp40[4];
  s32 temp_a2;
  s32 temp_s0;
  void *temp_v1;
  temp_s0 = *((s32 *) (((s8 *) arg0) + 0xBA8));
  if (temp_s0 != 0)
  {
    temp_a2 = temp_s0 * 0x14;
    temp_v1 = ((u8 *) (*((s32 *) (((s8 *) arg0) + 0x1CF8)))) + temp_a2;
    sp40[0] = *((s32 *) (((s8 *) arg0) + 0x1350));
    sp40[1] = (s32) (*((s16 *) (((s8 *) temp_v1) + 0xD4)));
    FUN_00226030(0x31, &sp40, temp_a2);
    *((s16 *) (((s8 *) arg0) + 0x1A58)) = (s16) (*((s16 *) (((s8 *) temp_v1) + 0xD4)));
    evaluate_character_animation_condition(arg0, 2);
    register_character_meta_control_transition(((u8 *) arg0) + 0x650, temp_s0);
  }
}
