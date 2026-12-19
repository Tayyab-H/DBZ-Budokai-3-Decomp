#include "m2c_prelude.h"

M2C_UNK start_character_script_input_task();
extern s32 D_00470570;

s32 FUN_001cba90(void *arg0, void *arg1)
{
  int new_var;
  void *temp_a0;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a0) + 8))) * 4;
  start_character_script_input_task(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)), *((s32 *) (((s8 *) temp_a0) + 4)), *((s32 *) (((s8 *) temp_a0) + 0)));
  return 1;
}

